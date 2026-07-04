import asyncio
import logging
import re
import struct
import subprocess
import queue
import threading
import time
from typing import Callable, List, Optional, Tuple
from bleak import BleakScanner, BleakClient
from dataclasses import dataclass
from .surreal_data_model import PoseData, ButtonStatus

# Configure logging
logging.basicConfig(level=logging.INFO)
logger = logging.getLogger(__name__)

# BLE Service and Characteristic UUIDs
TARGET_SERVICE = "6e401001-b5a3-f393-e0a9-e50e24dcca9e"
POSE_CHARACTERISTIC = "6e401002-b5a3-f393-e0a9-e50e24dcca9e"
BUTTON_CHARACTERISTIC = "6e401003-b5a3-f393-e0a9-e50e24dcca9e"
VIBRATION_CHARACTERISTIC = "6e401004-b5a3-f393-e0a9-e50e24dcca9e"

@dataclass
class BLEDevice:
    """BLE device information class"""
    name: str
    address: str
    battery_level: Optional[int] = None  # Battery level (0-100), None if not available

class SurrealSdk:
    """SurrealSdk class, encapsulates SurrealSdk related functionality"""
    
    def __init__(self):
        """Initialize SurrealSdk"""
        self.target_service = TARGET_SERVICE
        self.pose_characteristic = POSE_CHARACTERISTIC
        self.button_characteristic = BUTTON_CHARACTERISTIC
        self.vibration_characteristic = VIBRATION_CHARACTERISTIC
        self.client: Optional[BleakClient] = None
        self.is_connected = False
        self.loop: Optional[asyncio.AbstractEventLoop] = None
        self.data_callback: Optional[Callable[[PoseData], None]] = None
        self.button_callback: Optional[Callable[[ButtonStatus], None]] = None

        self.battery_callback: Optional[Callable[[int], None]] = None
        self.rssi_callback: Optional[Callable[[int], None]] = None  # RSSI callback
        self.disconnected_callback: Optional[Callable[[], None]] = None  # Disconnection callback
        self._is_disconnecting = False  # Flag to prevent callback during manual disconnect
        self._battery_update_task: Optional[asyncio.Task] = None  # Battery update task
        self._rssi_update_task: Optional[asyncio.Task] = None  # RSSI update task
        self._connected_device_address: Optional[str] = None  # Connected device address

        self._vibration_sequence = 0  # Vibration message sequence number
        self._setup_event_loop()

    def _setup_event_loop(self):
        """Set up event loop"""
        self.loop = asyncio.new_event_loop()
        asyncio.set_event_loop(self.loop)

    def set_battery_callback(self, callback: Callable[[int], None]):
        """
        Set battery level callback function
        
        Args:
            callback: Callback function for battery level updates, parameter is battery level (0-100)
        """
        self.battery_callback = callback

    def set_rssi_callback(self, callback: Callable[[int], None]):
        """
        Set RSSI level callback function
        
        Args:
            callback: Callback function for RSSI updates, parameter is RSSI value (dBm)
        """
        self.rssi_callback = callback

    def set_data_callback(self, callback: Callable[[PoseData], None]):
        """
        Set data reception callback function
        
        Args:
            callback: Callback function for receiving data, parameter is parsed PoseData object
        """
        self.data_callback = callback

    def set_button_callback(self, callback: Callable[[ButtonStatus], None]):
        """
        Set button data reception callback function
        
        Args:
            callback: Callback function for receiving button data, parameter is parsed ButtonStatus object
        """
        self.button_callback = callback

    def set_disconnected_callback(self, callback: Callable[[], None]):
        """
        Set disconnection callback function
        
        Args:
            callback: Callback function for disconnection events (no parameters)
        """
        self.disconnected_callback = callback

    async def scan_devices(self) -> List[BLEDevice]:
        """
        Scan for devices
        
        Returns:
            List[BLEDevice]: List of matching devices
        """
        try:
            logger.warning("Starting device scan...")
            devices = await BleakScanner.discover()
            filtered_devices = []

            for device in devices:
                if device.metadata.get('uuids'):
                    if self.target_service in device.metadata['uuids']:
                        filtered_devices.append(
                            BLEDevice(
                                name=device.name or "Unknown",
                                address=device.address
                            )
                        )
                        logger.info(f"Found device: {device.name or 'Unknown'} ({device.address})")
            
            logger.warning(f"Scan complete, found {len(filtered_devices)} matching devices out of {len(devices)} total")
            return filtered_devices
        except Exception as e:
            logger.error(f"Error scanning devices: {str(e)}")
            return []

    async def connect_device(self, device: BLEDevice) -> bool:
        """
        Connect to device and subscribe to characteristics
        
        Args:
            device: Device to connect to
            
        Returns:
            bool: Whether connection was successful
        """
        max_retries = 3
        retry_count = 0
        connection_timeout = 30.0 

        while retry_count < max_retries:
            try:
                logger.warning(f"Connecting to device: {device.name} ({device.address}) - Attempt {retry_count + 1}/{max_retries}")
                
                if self.client and self.is_connected:
                    await self.disconnect()
                
                # Create new client
                self.client = BleakClient(device.address)
                
                # Establish BLE connection (with timeout)
                await asyncio.wait_for(self.client.connect(), timeout=connection_timeout)
                self.is_connected = True
                logger.warning(f"[Connect] BLE connection successfully")
                
                # 连接成功后再设置断开回调（避免在连接过程中误触发）
                self.client.set_disconnected_callback(self._on_disconnected)
                logger.info(f"[Connect] Disconnection callback set after successful connection")
                
                # Subscribe to button data characteristic
                logger.warning(f"[Connect] Subscribing to button data characteristic: {self.button_characteristic}")
                await self.client.start_notify(
                    self.button_characteristic,
                    self._notification_handler
                )
                logger.warning(f"[Connect] Button data characteristic subscription successful")
                
                # 增加延迟，让设备有足够时间处理第一个订阅，避免数据流不稳定
                await asyncio.sleep(2.0)

                # Subscribe to Pose data characteristic
                logger.warning(f"[Connect] Subscribing to Pose data characteristic: {self.pose_characteristic}")
                await self.client.start_notify(
                    self.pose_characteristic,
                    self._notification_handler
                )
                logger.warning("Button data characteristic subscription successful")
                
                # Set connected device address for background tasks
                self._connected_device_address = device.address
                
                #Start periodic battery level updates (will read initial value in background)
                await self._start_battery_updates()
                
                #Start periodic RSSI updates (will read initial value in background)
                await self._start_rssi_updates()
                
                async def read_initial_device_info():
                    """Read initial device info in background"""
                    try:
                        logger.info(f"[Connect] Reading initial battery level in background...")
                        battery_start = time.time()
                        battery_level = await self.get_battery_level(device.address)
                        battery_duration = time.time() - battery_start
                        if battery_level is not None:
                            logger.warning(f"[Connect] Initial battery level: {battery_level}% (took {battery_duration:.2f}s)")
                            if self.battery_callback:
                                self.battery_callback(battery_level)
                        else:
                            logger.debug(f"[Connect] Battery level not available (took {battery_duration:.2f}s)")
                        
                        logger.info(f"[Connect] Reading initial RSSI level in background...")
                        rssi_start = time.time()
                        rssi_level = await self.get_rssi_level(device.address)
                        rssi_duration = time.time() - rssi_start
                        if rssi_level is not None:
                            logger.warning(f"[Connect] Initial RSSI level: {rssi_level} dBm (took {rssi_duration:.2f}s)")
                            if self.rssi_callback:
                                self.rssi_callback(rssi_level)
                        else:
                            logger.warning(f"[Connect] RSSI level not available (took {rssi_duration:.2f}s) - this may indicate a connection issue")
                    except Exception as e:
                        logger.warning(f"[Connect] Error reading initial device info in background: {str(e)}")
                
                # Start background task for initial device info (non-blocking)
                asyncio.create_task(read_initial_device_info())
                
                return True
                
            except asyncio.TimeoutError:
                retry_count += 1
                error_msg = f"Device connection timeout (Attempt {retry_count}/{max_retries})"
                logger.error(f"[Connect] {error_msg}")
                if retry_count < max_retries:
                    await asyncio.sleep(2)
                    continue
                return False
                
            except Exception as e:
                retry_count += 1
                # 区分不同类型的异常，保留实际的异常信息
                exception_type = type(e).__name__
                error_msg = f"Device connection failed: {exception_type} - {str(e)} (Attempt {retry_count}/{max_retries})"
                logger.error(f"[Connect] {error_msg}")
                if retry_count < max_retries:
                    await asyncio.sleep(2)
                    continue
                return False

    def _on_disconnected(self, client: BleakClient):
        """Handle disconnection event from BleakClient"""
        logger.warning(f"Device disconnected: {client.address}")
        self.is_connected = False
        
        # Stop battery updates
        self._stop_battery_updates(clear_address=True)
        
        # Stop RSSI updates
        self._stop_rssi_updates(clear_address=True)
        
        # Only call controller layer callback if not manually disconnecting
        # This prevents recursive calls when stop_session() calls disconnect()
        if not self._is_disconnecting and self.disconnected_callback:
            try:
                logger.warning("Unexpected disconnection detected, calling controller callback")
                self.disconnected_callback()
            except Exception as e:
                logger.error(f"Error in disconnected callback: {str(e)}")
        
        # Reset flag
        self._is_disconnecting = False

    def _notification_handler(self, sender, data):
        """Handle received data"""
        # Get characteristic UUID string
        sender_uuid = str(sender.uuid)
        
        if sender_uuid == self.pose_characteristic and self.data_callback:
            try:
                # Parse data into PoseData object
                pose_data = PoseData.from_bytes(data)
                self.data_callback(pose_data)
            except Exception as e:
                logger.error(f"Pose data parsing error: {str(e)}")
        elif sender_uuid == self.button_characteristic and self.button_callback:
            try:
                # Parse data into ButtonStatus object
                button_status = ButtonStatus.from_bytes(data)
                self.button_callback(button_status)
            except Exception as e:
                logger.error(f"Button data parsing error: {str(e)}")
        else:
            logger.warning(f"No matching characteristic, data length: {len(data)} bytes")

    def _get_battery_level_sync(self, device_address: str) -> Optional[int]:
        """
        Synchronous helper function to read battery level (runs in thread pool)
        
        Args:
            device_address: Device MAC address
            
        Returns:
            Optional[int]: Battery level (0-100), or None if not available
        """
        try:
            logger.info(f"Reading battery level via bluetoothctl for device: {device_address}")
            result = subprocess.run(
                ["bluetoothctl", "info", device_address],
                stdout=subprocess.PIPE,
                stderr=subprocess.PIPE,
                timeout=5,
                text=True
            )
            
            if result.returncode == 0:
                output = result.stdout
                # Parse "Battery Percentage: 0x35 (53)" format
                for line in output.split('\n'):
                    if 'Battery Percentage' in line:
                        logger.info(f"Found battery line: {line}")
                        # Extract hex value like "0x35" or decimal value like "(53)"
                        # Try to find decimal value in parentheses first
                        match = re.search(r'\((\d+)\)', line)
                        if match:
                            battery_level = int(match.group(1))
                            logger.warning(f"Battery level read via bluetoothctl: {battery_level}%")
                            return battery_level
                        # Try to find hex value
                        match = re.search(r'0x([0-9a-fA-F]+)', line)
                        if match:
                            battery_level = int(match.group(1), 16)
                            logger.warning(f"Battery level read via bluetoothctl: {battery_level}%")
                            return battery_level
                logger.debug("Battery Percentage line not found in bluetoothctl output")
            else:
                logger.debug(f"bluetoothctl command failed with return code {result.returncode}")
        except subprocess.TimeoutExpired:
            logger.debug("bluetoothctl command timeout")
        except Exception as e:
            logger.debug(f"bluetoothctl battery read failed: {str(e)}")
        
        return None

    async def get_battery_level(self, device_address: Optional[str] = None) -> Optional[int]:
        """
        Read battery level from device using bluetoothctl (non-blocking)
        
        Args:
            device_address: Device MAC address (required)
            
        Returns:
            Optional[int]: Battery level (0-100), or None if not available
        """
        if not device_address:
            return None
        
        if not self.loop:
            logger.warning("Event loop not available, falling back to sync call")
            return self._get_battery_level_sync(device_address)
        
        try:
            # Run blocking subprocess call in thread pool to avoid blocking event loop
            battery_level = await self.loop.run_in_executor(
                None,
                self._get_battery_level_sync,
                device_address
            )
            return battery_level
        except Exception as e:
            logger.debug(f"Error executing battery level read in thread pool: {str(e)}")
            return None

    async def _start_battery_updates(self):
        """Start periodic battery level updates"""
        # Save address before stopping (which clears it)
        device_address = self._connected_device_address
        self._stop_battery_updates()  # Stop any existing task
        
        if not device_address:
            logger.warning("Cannot start battery updates: no device address")
            return
        
        # Restore address after stopping
        self._connected_device_address = device_address
        
        async def battery_update_loop():
            """Periodic battery level update loop"""
            logger.warning("Battery update loop started")
            while self.is_connected and self._connected_device_address:
                try:
                    await asyncio.sleep(30)  # Wait 30 seconds
                    if self.is_connected and self._connected_device_address:
                        battery_level = await self.get_battery_level(self._connected_device_address)
                        if battery_level is not None:
                            logger.warning(f"Battery level updated: {battery_level}%")
                            if self.battery_callback:
                                self.battery_callback(battery_level)
                except asyncio.CancelledError:
                    logger.warning("Battery update loop cancelled")
                    break
                except Exception as e:
                    logger.warning(f"Error in battery update loop: {str(e)}")
        
        # Create task directly since we're already in async context
        try:
            self._battery_update_task = asyncio.create_task(battery_update_loop())
            logger.info("Battery update task started (30s interval)")
        except Exception as e:
            logger.warning(f"Failed to start battery update task: {str(e)}")
    
    def _stop_battery_updates(self, clear_address=False):
        """Stop periodic battery level updates
        
        Args:
            clear_address: If True, also clear the connected device address
        """
        if self._battery_update_task:
            try:
                if self.loop and self.loop.is_running():
                    self.loop.call_soon_threadsafe(self._battery_update_task.cancel)
                else:
                    self._battery_update_task.cancel()
            except Exception:
                pass
            self._battery_update_task = None
        if clear_address:
            self._connected_device_address = None

    def _get_rssi_level_sync(self, device_address: str) -> Optional[int]:
        """
        Synchronous helper function to read RSSI level (runs in thread pool)
        
        Args:
            device_address: Device MAC address
            
        Returns:
            Optional[int]: RSSI value (dBm), or None if not available
        """
        try:
            import time as time_module
            
            # 尝试两种地址类型: LE Random (2) 和 LE Public (1)
            for addr_type in [2, 1]:
                try:
                    process = subprocess.Popen(
                        ['sudo', '-S', 'bluetoothctl'],
                        stdin=subprocess.PIPE,
                        stdout=subprocess.PIPE,
                        stderr=subprocess.STDOUT,
                        text=True,
                        bufsize=1  # 行缓冲
                    )
                    # 先发送密码
                    process.stdin.write("1\n")
                    process.stdin.flush()
                    
                    # 等待bluetoothctl启动
                    time_module.sleep(0.5)
                    
                    # 发送命令序列
                    commands = [
                        "menu mgmt\n",
                        f"conn-info -t {addr_type} {device_address}\n",
                        "quit\n"
                    ]
                    
                    for cmd in commands:
                        if process.stdin:
                            process.stdin.write(cmd)
                            process.stdin.flush()
                        time_module.sleep(0.2)  # 每个命令之间等待
                    
                    # 等待进程结束并获取输出
                    try:
                        stdout, _ = process.communicate(timeout=8)
                    except subprocess.TimeoutExpired:
                        process.kill()
                        stdout, _ = process.communicate()
                    
                    # 确保进程完全结束（避免僵尸进程）
                    try:
                        process.wait(timeout=1)
                    except subprocess.TimeoutExpired:
                        logger.warning(f"Process {process.pid} did not terminate after kill")
                    except Exception:
                        pass
                    
                    # 解析 RSSI 值
                    for line in stdout.split('\n'):
                        # 跳过帮助菜单中的RSSI（包含"Threshold"或"find-service"）
                        if 'RSSI' in line and ('Threshold' in line or 'find-service' in line):
                            continue
                        
                        # 查找真正的RSSI值
                        # 格式: "RSSI -54 TX power 4" 或 "[Surreal Touch L 374B]> RSSI -62 TX power 4"
                        if 'RSSI' in line:
                            match = re.search(r'RSSI\s+(-?\d+)', line)
                            if match:
                                rssi_value = int(match.group(1))
                                logger.warning(f"RSSI level read: {rssi_value} dBm")
                                return rssi_value
                    
                    # 如果第一种类型失败，尝试第二种
                    if addr_type == 2:
                        logger.debug(f"RSSI not found with LE Random, trying LE Public")
                    
                except subprocess.TimeoutExpired:
                    logger.debug(f"bluetoothctl timeout for address type {addr_type}")
                    # 确保进程被清理
                    if 'process' in locals() and process:
                        try:
                            process.kill()
                            process.wait(timeout=1)
                        except Exception:
                            pass
                    continue
                except Exception as e:
                    logger.debug(f"Error reading RSSI with type {addr_type}: {str(e)}")
                    # 确保进程被清理
                    if 'process' in locals() and process:
                        try:
                            if process.stdin:
                                process.stdin.close()
                            process.kill()
                            process.wait(timeout=1)
                        except Exception:
                            pass
                    continue
            
            logger.debug("Failed to read RSSI with both address types")
            
        except Exception as e:
            logger.warning(f"bluetoothctl RSSI read failed: {str(e)}")
        
        return None

    async def get_rssi_level(self, device_address: Optional[str] = None) -> Optional[int]:
        """
        Read RSSI level from device using bluetoothctl mgmt command (non-blocking)
        
        Args:
            device_address: Device MAC address (required)
            
        Returns:
            Optional[int]: RSSI value (dBm), or None if not available
        """
        if not device_address:
            return None
        
        if not self.loop:
            logger.warning("Event loop not available, falling back to sync call")
            return self._get_rssi_level_sync(device_address)
        
        try:
            # Run blocking subprocess call in thread pool to avoid blocking event loop
            rssi_level = await self.loop.run_in_executor(
                None,
                self._get_rssi_level_sync,
                device_address
            )
            return rssi_level
        except Exception as e:
            logger.debug(f"Error executing RSSI level read in thread pool: {str(e)}")
            return None

    async def _start_rssi_updates(self):
        """Start periodic RSSI level updates"""
        # Save address before stopping (which clears it)
        device_address = self._connected_device_address
        self._stop_rssi_updates()  # Stop any existing task
        
        if not device_address:
            logger.warning("Cannot start RSSI updates: no device address")
            return
        
        # Restore address after stopping
        self._connected_device_address = device_address
        
        async def rssi_update_loop():
            """Periodic RSSI level update loop (优化版：降低频率，添加超时保护)"""
            logger.warning("RSSI update loop started")
            while self.is_connected and self._connected_device_address:
                try:
                    await asyncio.sleep(5)  # Wait 5 seconds (降低频率避免阻塞事件循环)
                    if self.is_connected and self._connected_device_address:
                        # 添加超时保护，避免长时间阻塞
                        try:
                            rssi_level = await asyncio.wait_for(
                                self.get_rssi_level(self._connected_device_address),
                                timeout=3.0  # 3 秒超时
                            )
                            if rssi_level is not None:
                                logger.warning(f"RSSI level updated: {rssi_level} dBm")
                                if self.rssi_callback:
                                    self.rssi_callback(rssi_level)
                        except asyncio.TimeoutError:
                            logger.warning("RSSI read timeout (3s), skipping this update")
                except asyncio.CancelledError:
                    logger.warning("RSSI update loop cancelled")
                    break
                except Exception as e:
                    logger.warning(f"Error in RSSI update loop: {str(e)}")
        
        # Create task directly since we're already in async context
        try:
            self._rssi_update_task = asyncio.create_task(rssi_update_loop())
            logger.warning("RSSI update task started (5s interval)")
        except Exception as e:
            logger.warning(f"Failed to start RSSI update task: {str(e)}")
    
    def _stop_rssi_updates(self, clear_address=False):
        """Stop periodic RSSI level updates
        
        Args:
            clear_address: If True, also clear the connected device address
        """
        if self._rssi_update_task:
            try:
                if self.loop and self.loop.is_running():
                    self.loop.call_soon_threadsafe(self._rssi_update_task.cancel)
                else:
                    self._rssi_update_task.cancel()
            except Exception:
                pass
            self._rssi_update_task = None
        if clear_address:
            self._connected_device_address = None

    async def disconnect(self):
        """Disconnect from device"""
        # 停止后台任务
        self._stop_battery_updates(clear_address=True)
        self._stop_rssi_updates(clear_address=True)
        
        if self.client and self.is_connected:
            try:
                logger.info("Disconnecting from device...")
                self._is_disconnecting = True
                
                await self.client.disconnect()    
                self.is_connected = False
                self.client = None
                logger.info("Device disconnected")
            except Exception as e:
                logger.error(f"Error disconnecting: {str(e)}")
                self.is_connected = False
                logger.warning("Connection state reset after disconnect failure - client reference retained for cleanup")


    def stop(self):
        """Stop SDK"""
        if self.loop and self.loop.is_running():
            self.loop.call_soon_threadsafe(self.loop.stop)
        if self.client and self.is_connected:
            asyncio.run_coroutine_threadsafe(self.disconnect(), self.loop)

    async def send_vibration(self, amplitude: int, frequency: int, duration_ms: int) -> bool:
        """
        Send vibration message to device
        
        Args:
            amplitude: Vibration amplitude (0-10000)
            frequency: Vibration frequency (20-300 Hz)
            duration_ms: Vibration duration (>= 30ms)
            
        Returns:
            bool: Whether send was successful
        """
        if not self.client or not self.is_connected:
            logger.error("Device not connected, cannot send vibration message")
            return False
            
        try:
            # Parameter validation
            if not (0 <= amplitude <= 10000):
                logger.error(f"Vibration amplitude out of range (0-10000): {amplitude}")
                return False
            if not (20 <= frequency <= 300):
                logger.error(f"Vibration frequency out of range (20-300Hz): {frequency}")
                return False
            if duration_ms < 30:
                logger.error(f"Vibration duration too short (>= 30ms): {duration_ms}")
                return False
                
            # Construct vibration message data
            # Pack data using little-endian
            data = struct.pack('<BHHHHI',
                0x18,                  # Fixed value 0x18 (uint8_t)
                0x000a,               # Fixed value 0x000a (uint16_t)
                self._vibration_sequence,  # Sequence number (uint16_t)
                amplitude,                 # Amplitude (uint16_t)
                frequency,                 # Frequency (uint16_t)
                duration_ms               # Duration (uint32_t)
            )
            
            # Send data
            await self.client.write_gatt_char(
                self.vibration_characteristic,
                data
            )
            
            # Update sequence number
            self._vibration_sequence = (self._vibration_sequence + 1) % 65536
            
            # logger.info(f"Vibration message sent successfully: Amplitude={amplitude}, Frequency={frequency}Hz, Duration={duration_ms}ms")
            return True
            
        except Exception as e:
            logger.error(f"Failed to send vibration message: {str(e)}")
            return False 