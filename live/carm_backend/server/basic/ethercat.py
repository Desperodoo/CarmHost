import re
import json #? for test
import logging
import subprocess
import xml.etree.ElementTree as ET
from collections import defaultdict

RunInDebug = False

def getSlavesOutput() -> str:
    """
    Get the information of all slaves in the ethercat network

    Returns: str: ethercat slaves output with all devices
    """
    try:
        if RunInDebug:
            with open('slaves', 'r') as f:
                return f.read()
        process = subprocess.run('ethercat slaves', shell=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        out = process.stdout.decode('utf-8', errors='ignore') 
        err = process.stderr.decode('utf-8', errors='ignore')
        print("ethercat slaves output:", out)
        print("ethercat slaves stderr:", err, end='')
        #todo check return code
        return out
    except Exception as e:
        print(e)
    return ''

def getCstructOutput() -> str:
    """
    Get the cstruct of the ethercat network

    Returns: str: ethercat cstruct output
    """
    try:
        if RunInDebug:
            with open('cstruct', 'r') as f:
                return f.read()
        process = subprocess.run('ethercat cstruct', shell=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        out = process.stdout.decode('utf-8', errors='ignore') 
        err = process.stderr.decode('utf-8', errors='ignore')
        print("ethercat cstruct output:", out)
        print("ethercat cstruct stderr:", err, end='')
        #todo check return code
        return out
    except Exception as e:
        print(e)
    return ''

def getSupportMode(master: str, position: str) -> int:
    """
    Get the support mode of the ethercat network

    Args:
        master (str): master number
        position (str): slave position

    Returns: int: support mode
    """
    try:
        if RunInDebug:
            return 165
        process = subprocess.run(f'ethercat upload -m {master} -p {position} -t uint32 0x6502 0', shell=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        out = process.stdout.decode('utf-8') 
        err = process.stderr.decode('utf-8')

        if process.returncode != 0:
            print("ethercat support_mode stderr:", err, end='')
            return -1
        print("ethercat support_mode output:", out,end='')
        mode:list = out.split(' ')
        return int(mode[1])
    except Exception as e:
        print(e)
    return -1

def getConfigModuleIdentList(master: str, position: str) -> int:
    """
    Get the Configured Module Ident List of the ethercat network

    Args:
        master (str): master number
        position (str): slave position

    Returns: int: Configured Module Ident List
    """
    try:
        if RunInDebug:
            return -1
        process = subprocess.run(f'ethercat upload -m {master} -p {position} -t uint8 0xf030 0', shell=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        out = process.stdout.decode('utf-8') 
        err = process.stderr.decode('utf-8')

        if process.returncode != 0:
            print("ethercat ConfigModuleIdentList stderr:", err, end='')
            return -1
        print("ethercat ConfigModuleIdentList output:", out,end='')
        mode:list = out.split(' ')
        return int(mode[1])
    except Exception as e:
        print(e)
    return -1

def getDigitalInputMask(master: str, position: str) -> int:
    """
    Get the digital input mask of the ethercat network

    Args:
        master (str): master number
        position (str): slave position

    Returns: int: digital input mask
    """
    try:
        if RunInDebug:
            return 0xFFFFFFFF
        process = subprocess.run(f'ethercat upload -m {master} -p {position} -t uint32 0x60fd 0', shell=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        out = process.stdout.decode('utf-8') 
        err = process.stderr.decode('utf-8')

        if process.returncode != 0:
            print("ethercat digital input mask stderr:", err, end='')
            return 0
        return 0xFFFFFFFF
    except Exception as e:
        print(e)
    return 0

def getDigitalOutputMask(master: str, position: str) -> int:
    """
    Get the digital output mask of the ethercat network

    Args:
        master (str): master number
        position (str): slave position

    Returns: int: digital output mask
    """
    try:
        if RunInDebug:
            return 0xFFFFFFFF
        process = subprocess.run(f'ethercat upload -m {master} -p {position} -t uint32 0x60fe 1', shell=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        out = process.stdout.decode('utf-8') 
        err = process.stderr.decode('utf-8')

        if process.returncode != 0:
            print("ethercat digital output mask stderr:", err, end='')
            return 0
        return 0xFFFFFFFF
    except Exception as e:
        print(e)
    return 0

def getAssignActivate(master: str, position: str) -> str:
    """
    Get the assign_activate of the ethercat network

    Args:
        master (str): master number
        position (str): slave position

    Returns: str: assign_activate
    """
    try:
        if RunInDebug:
            return "300"
        process = subprocess.run(f'ethercat upload -m {master} -p {position} -t uint16 0x1c32 4', shell=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        out = process.stdout.decode('utf-8')
        err = process.stderr.decode('utf-8')

        if process.returncode != 0:
            print("ethercat assign_activate stderr:", err, end='')
            return "0"

        mode:list = out.split(' ')
        if int(mode[1]) & 0x4:
            return "300"
        else:
            return "0"
    except Exception as e:
        print(e)
    return "0"

def setSlaveAlias(master_id: int, ring_pos: int, alias: int) -> bool:
    """
    Set the alias of the slave in the ethercat network
    Args:
        master_id (int): master number
        ring_pos (int): ring position of the slave
        alias (int): new alias of the slave
    Returns: bool: True if success, False if failed
    """
    try:
        if RunInDebug:
            return True
        process = subprocess.run(f'ethercat alias -m {master_id} -p {ring_pos} {alias}', shell=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        out = process.stdout.decode('utf-8') 
        err = process.stderr.decode('utf-8')

        if process.returncode != 0:
            print("ethercat alias stderr:", err, end='')
            return False
        print("ethercat alias output:", out,end='')
        return True
    except Exception as e:
        print(e)
    return False

def parseSlavesInfo(info: str) -> tuple:
    """
    Parse the ethercat slaves information by ethercat slaves command

    Args:
        info (str): ethercat slaves output with single device

    Returns:
        tuple: 1. Master number,
               2. list of tuples, each tuple contains the slave information
    """
    regex = r"(\d+)\s+(\d+):(\d+)\s+(\S+)\s+(\S)\s+(.+)"
    masterRe = r"Master(\d+)"
    try:
        matches: list = re.findall(regex, info, re.M)
        master = re.search(masterRe, info)
        master = master.group(1) if master else '0'
        return master, matches
    except Exception as e:
        logging.exception(e)
    return '', []

def parseSlavesOutput(infos: str) -> list:
    """
    Parse the ethercat slaves information by ethercat slaves command

    Args:
        info (str): ethercat slaves output with all devices

    Returns:
        list: list of tuples, each tuple contains the original slave information
    """
    infoList = []
    while True:
        idx = infos.rfind('Master')  # find the last Master
        if idx == -1:
            if len(infos) > 0: # slaves output has no Master information
                return [infos]
            else:
                break
        info = infos[idx:] # get the last one
        infos = infos[0:idx] # cut the front
        infoList.append(info)
    return infoList

def dumpsSlaves(output:str = None) -> list:
    """
    Dump all slaves information to json file

    Returns:
        list: list of tuples, each tuple contains the slave information
    """
    slaves = list()
    outputs = parseSlavesOutput(output if output else getSlavesOutput())
    for output in outputs:
        master, infos = parseSlavesInfo(output)
        for info in infos:
            slaves.append({
                'ec_master': master,
                'ec_ring_position': info[0],
                'ec_alias': info[1],
                'ec_position': info[2],
                'ec_state': info[3],
                'ec_flag': info[4],
                'ec_name': info[5],
            })
    return sorted(slaves, key=lambda v:(v["ec_master"], v["ec_ring_position"]))

def parsePdoEntrys(cstruct:str) -> list:
    """
    Parse the pdo entrys in the cstruct
    
    Args:
        cstruct (str): ethercat cstruct output with single device
        
    Returns:
        list: list of tuples, each tuple contains the pdo entry information
    """
    regex = r"\{(0x[0-9a-fA-F]+),\s*(0x[0-9a-fA-F]+),\s*(\d+)\},\s*(?:\/\*\s*(.*?)\s*\*\/)?"
    try:
        matches = re.findall(regex, cstruct)
        return matches
    except Exception as e:
        logging.exception(e)
    return []

def parsePdos(cstruct: str) -> list:
    """
    Parse the pdos in the cstruct

    Args:
        cstruct (str): ethercat cstruct output with single device

    Returns:
        list: list of tuples, each tuple contains the pdo information
    """
    regex = r"\{(0x[0-9a-fA-F]+),\s*(\d+),\s*slave_\d+_pdo_entries\s*\+\s*(\d+)\}"
    try:
        matches = re.findall(regex, cstruct)
        return matches
    except Exception as e:
        logging.exception(e)
    return []

def parseSyncs(cstruct: str) -> list:
    """
    Parse the syncs in the cstruct

    Args:
        cstruct (str): ethercat cstruct output with single device

    Returns:
        list: list of tuples, each tuple contains the sync information
    """
    regex = r"\{(\d+),\s*(EC_DIR_[A-Z]+),\s*(\d+),\s*(slave_\d+_pdos\s*\+\s*\d+|NULL),\s*(EC_WD_[A-Z]+)\}"
    try:
        matches = re.findall(regex, cstruct)
        for i, match in enumerate(matches):
            if match[3] == 'NULL':
                matches[i] = match[:3] + ('0',) + match[4:]
            else:
                pdosRe = r"slave_\d+_pdos\s*\+\s*(\d+)"
                pdosMatches = re.search(pdosRe, match[3])
                matches[i] = match[:3] + (pdosMatches.group(1),) + match[4:]
        return matches
    except Exception as e:
        logging.exception(e)
    return []

def parseCstructInfo(cstruct: str) -> tuple:
    """
    Parse the cstruct information

    Args:
        cstruct (str): ethercat cstruct output with single device

    Returns:
        tuple: tuple contains the cstruct information
    """
    vendorIdRe = r"Vendor ID:\s*(0x[0-9a-fA-F]+)"
    productIdRe = r"Product code:\s*(0x[0-9a-fA-F]+)"
    revisionNumberRe = r"Revision number:\s*(0x[0-9a-fA-F]+)"
    positionRe =  r"Master (\d+), Slave ([0-9a-fA-F]+)(?:, \"(.+)\")?"
    try:
        vendorId = re.search(vendorIdRe, cstruct).group(1)
        productId = re.search(productIdRe, cstruct).group(1)
        revisionNumber = re.search(revisionNumberRe, cstruct).group(1)
        position = re.search(positionRe, cstruct).groups()
        return (vendorId, productId, revisionNumber) + position
    except Exception as e:
        logging.exception(e)
    return None

def dumpsCstructInfo(cstruct: str) -> tuple:
    """
    Dump the cstruct information to json file

    Args:
        cstruct (str): ethercat cstruct output with single device

    Returns:
        Product Name; Device Configuration
    """
    pdoEntrys = parsePdoEntrys(cstruct)
    pdos = parsePdos(cstruct)
    syncs = parseSyncs(cstruct)
    cstructInfo = parseCstructInfo(cstruct)

    rtuDevice = dict()
    rtuDevice['vendor_id'] = cstructInfo[0][2:]
    rtuDevice['product_code'] = cstructInfo[1][2:]
    rtuDevice['ec_master'] = cstructInfo[3]
    rtuDevice['ec_ring_position'] = str(int(cstructInfo[4], 16))
    rtuDevice['pdo_entrys'] = []
    for entry in pdoEntrys:
        rtuDevice['pdo_entrys'].append({
            'index': entry[0][2:],
            'subindex': int(entry[1], base=16),
            'bit_length': int(entry[2]),
            "desc": entry[3]
        })
    rtuDevice['pdos'] = []
    for pdo in pdos:
        rtuDevice['pdos'].append({
            'index': pdo[0][2:],
            'n_entries': int(pdo[1])
        })
    rtuDevice['syncs'] = []
    for sync in syncs:
        rtuDevice['syncs'].append({
            'index': int(sync[0]),
            'dir': sync[1],
            'n_pdos': int(sync[2]),
            'watchdog_mode': sync[4]
        })
    # 设备型号（文件名），设备配置信息
    return cstructInfo[-1], rtuDevice 

def parseCstructOutput(cstruct: str) -> list:
    """
    Parse all cstruct information to a list

    Args:
        cstruct (str): ethercat cstruct output

    Returns:
        list: list of tuples, each tuple contains the cstruct information
    """
    cstructList = []
    while True:
        idx = cstruct.rfind('/* Master')  # find the last Master
        if idx == -1:
            break
        cs = cstruct[idx:] # get the last one
        cstruct = cstruct[0:idx] # cut the front
        cstructList.append(cs)
    return cstructList

def dumpsCstruct(output:str = None) -> dict:
    """
    Dump all cstruct information to json file

    Args:
        cstructList (list): list of cstruct information
    """
    cs = list()
    outputs = parseCstructOutput(output if output else getCstructOutput())
    for output in outputs:
        name, config = dumpsCstructInfo(output)
        print(name, ": \n\n", json.dumps(config))
        cs.append(config)
        print('-----------------')
    # 先根据 ec_master，然后再根据 ec_ring_position 排序
    return sorted(cs, key=lambda v:(v["ec_master"], v["ec_ring_position"]))

class ESIParser:
    def __init__(self, xml_path):
        self.tree = ET.parse(xml_path)
        self.root = self.tree.getroot()
        self.device_info = {
            'vendor': {},
            'devices': [],
            'modules':[]
        }

    def _parse_number(self, num_str: str) -> int:
        if num_str is None:
            return 0
        if len(num_str) == 0:
            return 0
        if num_str.startswith('#x'):
            return int(num_str.replace('#x', ''), 16)
        return int(num_str)

    def parse_vendor(self):
        vendor_node = self.root.find('.//Vendor')
        if vendor_node:
            self.device_info['vendor'] = {
                'id': self._parse_number(vendor_node.findtext('Id')),
                'name': vendor_node.findtext('Name')
            }

    def _parse_slot_index_increment(self, slots_elem):
        if(slots_elem is not None):
            sii = self._parse_number(slots_elem.get('SlotIndexIncrement'))
            if sii != 0:
                return sii
            slot_elem = slots_elem.find('Slot')
            if (slot_elem is not None):
                sii = self._parse_number(slot_elem.get('SlotIndexIncrement'))
                if sii != 0:
                    return sii
        return 0

    def _parse_slot_pdo_increment(self, slots_elem):
        if(slots_elem is not None):
            spi = self._parse_number(slots_elem.get('SlotPdoIncrement'))
            if spi != 0:
                return spi
            slot_elem = slots_elem.find('Slot')
            if (slot_elem is not None):
                spi = self._parse_number(slot_elem.get('SlotPdoIncrement'))
                if spi != 0:
                    return spi
        return 0

    def _parse_slot(self, slots_elem) -> []:
        slots = []
        if(slots_elem is not None):
            for slot in slots_elem.findall('Slot'):
                slots.append(self._parse_number(slot.findtext('ModuleIdent')))
        return slots

    def parse_devices(self):
        devices = self.root.find('.//Devices')
        for device in devices.findall('Device'):
            type_elem = device.find('Type')
            slots_elem = device.find('Slots')
            device_config = {
                'name': type_elem.text,
                'product_code': self._parse_number(type_elem.get('ProductCode')),
                'revision_number': self._parse_number(type_elem.get('RevisionNo')),
                'revision': self._parse_number(type_elem.get('RevisionNo')),
                'pdos': self._get_pdo_mappings(device),
                'init_cmds' : self._get_init_cmds(device),
                'slot_index_increment': self._parse_slot_index_increment(slots_elem),
                'slot_pdo_increment': self._parse_slot_pdo_increment(slots_elem)
            }

            self.device_info['devices'].append(device_config)

    def _get_pdo_mappings(self, device_node):
        pdo_config = {'rx': [], 'tx': []}
        for rx_pdo in device_node.findall('RxPdo'):
            if (sm := rx_pdo.get('Sm')) and sm.isdigit():
                rxpdo_config = {
                    'name' : rx_pdo.find('Name').text,
                    'index': self._parse_number(rx_pdo.find('Index').text),
                    'entry': [],
                    'sm' : sm
                }
                for entry in rx_pdo.findall('Entry'):
                    rxpdo_config['entry'].extend([
                        {'index': self._parse_number(entry.find('Index').text),
                        'subindex': self._parse_number(entry.findtext('SubIndex')),
                        'bit_length': self._parse_number(entry.find('BitLen').text),
                        'desc': entry.findtext('Name') or ""}
                    ])
                pdo_config['rx'].append(rxpdo_config)
        for tx_pdo in device_node.findall('TxPdo'):
            if (sm := tx_pdo.get('Sm')) and sm.isdigit():
                txpdo_config = {
                    'name' : tx_pdo.find('Name').text,
                    'index': self._parse_number(tx_pdo.find('Index').text),
                    'entry': [],
                    'sm' : sm
                }
                for entry in tx_pdo.findall('Entry'):
                    txpdo_config['entry'].extend([
                        {'index': self._parse_number(entry.find('Index').text),
                        'subindex': self._parse_number(entry.findtext('SubIndex')),
                        'bit_length': self._parse_number(entry.find('BitLen').text),
                        'desc': entry.findtext('Name') or ""}
                    ])
                pdo_config['tx'].append(txpdo_config)
        return pdo_config

    def _getDTBitSize(self, device_node, index, subindex):
        data_types = device_node.find('Profile/Dictionary/DataTypes')
        type_name = f"DT{hex(index)[2:]}"
        for data_type in data_types.findall('DataType'):
            if type_name == data_type.findtext('Name'):
                for subItem in data_type.findall('SubItem'):
                    if subindex == self._parse_number(subItem.find('SubIdx').text):
                        return self._parse_number(subItem.find('BitSize').text)
        return 0

    def _get_init_cmds(self, device_node):
        init_cmds = []
        coe_node = device_node.find('Mailbox/CoE')
        if(coe_node is not None):
            for cmd in coe_node.findall('InitCmd'):
                cmd_config = {
                    'index': self._parse_number(cmd.find('Index').text),
                    'subindex': self._parse_number(cmd.findtext('SubIndex')),
                    'data': int(cmd.find('Data').text, 16),
                    'comment': cmd.findtext('Comment') or "",
                    'bit_size': int(len(cmd.find('Data').text) * 4)
                }
                init_cmds.append(cmd_config)
        return init_cmds

    def parse_modules(self):
        modules = self.root.find('.//Modules')
        if(modules is not None):
            for module in modules.findall('Module'):
                module_config = {
                    'module_ident': self._parse_number(module.find('Type').get('ModuleIdent')),
                    'name': module.findtext('Type'),
                    'pdos': self._get_pdo_mappings(module),
                    'init_cmds' : self._get_init_cmds(module)
                }
                self.device_info['modules'].append(module_config)

    def parse_servo_devices(self):
        devices = self.root.find('.//Devices')
        for device in devices.findall('Device'):
            type_elem = device.find('Type')
            slots_elem = device.find('Slots')
            slots = self._parse_slot(slots_elem)
            mask = self._get_dido_mask_by_object(device)
            device_config = {
                'name': type_elem.text,
                'product_code': self._parse_number(type_elem.get('ProductCode')),
                'revision_number': self._parse_number(type_elem.get('RevisionNo')),
                'revision': self._parse_number(type_elem.get('RevisionNo')),
                'pdos': self._get_all_pdo_mappings(device),
                'init_cmds' : self._get_init_cmds(device),
                'slot_index_increment': self._parse_slot_index_increment(slots_elem),
                'slot_pdo_increment': self._parse_slot_pdo_increment(slots_elem),
                'slots' : slots,
                'motor_num': self._get_motor_num(self._get_pdo_mappings(device), len(slots)),
                'do_mask': mask['do_mask'],
                'di_mask': mask['di_mask']
            }

            self.device_info['devices'].append(device_config)

    def parse_servo_modules(self):
        modules = self.root.find('.//Modules')
        if(modules is not None):
            for module in modules.findall('Module'):
                mask = self._get_dido_mask_by_object(module)
                module_config = {
                    'module_ident': self._parse_number(module.find('Type').get('ModuleIdent')),
                    'name': module.findtext('Type'),
                    'pdos': self._get_all_pdo_mappings(module),
                    'init_cmds' : self._get_init_cmds(module),
                    'do_mask': mask['do_mask'],
                    'di_mask': mask['di_mask']
                }
                self.device_info['modules'].append(module_config)

    def _get_motor_num(self, pdos, slot_num) -> int:
        if(slot_num != 0):
            return slot_num
        elif (len(pdos['rx']) > 1):
            delta = pdos['rx'][len(pdos['rx'])-1]['index'] - pdos['rx'][0]['index']
            if delta % 0x10 != 0:
                return 1
            else:
                return len(pdos['rx'])
        else:
            return len(pdos['rx'])

    def _get_all_pdo_mappings(self, device_node):
        pdo_config = {'rx': [], 'tx': []}
        for rx_pdo in device_node.findall('RxPdo'):
            rxpdo_config = {
                'name' : rx_pdo.find('Name').text,
                'index': self._parse_number(rx_pdo.find('Index').text),
                'entry': []
            }
            for entry in rx_pdo.findall('Entry'):
                rxpdo_config['entry'].extend([
                    {'index': self._parse_number(entry.find('Index').text),
                    'subindex': self._parse_number(entry.findtext('SubIndex')),
                    'bit_length': self._parse_number(entry.find('BitLen').text),
                    'desc': entry.findtext('Name') or ""}
                ])
            pdo_config['rx'].append(rxpdo_config)
        for tx_pdo in device_node.findall('TxPdo'):
            txpdo_config = {
                'name' : tx_pdo.find('Name').text,
                'index': self._parse_number(tx_pdo.find('Index').text),
                'entry': []
            }
            for entry in tx_pdo.findall('Entry'):
                txpdo_config['entry'].extend([
                    {'index': self._parse_number(entry.find('Index').text),
                    'subindex': self._parse_number(entry.findtext('SubIndex')),
                    'bit_length': self._parse_number(entry.find('BitLen').text),
                    'desc': entry.findtext('Name') or ""}
                ])
            pdo_config['tx'].append(txpdo_config)
        return pdo_config

    def _get_dummy(self, device) -> {}:
        dummy_rx_i = []
        dummy_tx_i = []
        dummy_rx_s = []
        dummy_tx_s = []

        if (len(device['slots']) != 0):
            for i in range(len(device['slots'])):
                dummy_rx_found =  False
                dummy_rx_index = 0
                dummy_rx_subindex = 0
                dummy_tx_found =  False
                dummy_tx_index = 0
                dummy_tx_subindex = 0
                for module in self.device_info['modules']:
                    if (module['module_ident'] == device['slots'][i]):
                        for rx_pdo in module['pdos']['rx']:
                            for entry in rx_pdo['entry']:
                                if (dummy_rx_found == False) and (entry['index'] < 0x6000) and (entry['bit_length'] == 8):
                                    dummy_rx_found = True
                                    dummy_rx_index = entry['index']
                                    dummy_rx_subindex = entry['subindex']
                                    break
                            if (dummy_rx_found == True):
                                break
                        for tx_pdo in module['pdos']['tx']:
                            for entry in tx_pdo['entry']:
                                if (dummy_tx_found == False) and (entry['index'] < 0x6000) and (entry['bit_length'] == 8):
                                    dummy_tx_found = True
                                    dummy_tx_index = entry['index']
                                    dummy_tx_subindex = entry['subindex']
                                    break
                            if (dummy_tx_found == True):
                                break
                        if dummy_rx_found and dummy_tx_found :
                            dummy_rx_i.append(dummy_rx_index + i * 0x800)
                            dummy_rx_s.append(dummy_rx_subindex)
                            dummy_tx_i.append(dummy_tx_index + i * 0x800)
                            dummy_tx_s.append(dummy_tx_subindex)
                        break
        else:
            for rx_pdo in device['pdos']['rx']:
                for entry in rx_pdo['entry']:
                    if (entry['index'] < 0x6000) and (entry['bit_length'] == 8):
                        if entry['index'] not in dummy_rx_i :
                            dummy_rx_i.append(entry['index'])
                            dummy_rx_s.append(entry['subindex'])
                        break
            for tx_pdo in device['pdos']['tx']:
                for entry in tx_pdo['entry']:
                    if (entry['index'] < 0x6000) and (entry['bit_length'] == 8):
                        if entry['index'] not in dummy_tx_i :
                            dummy_tx_i.append(entry['index'])
                            dummy_tx_s.append(entry['subindex'])
                        break

        return {
            'dummy_rx_index':dummy_rx_i,
            'dummy_rx_subindex': dummy_rx_s,
            'dummy_tx_index': dummy_tx_i,
            'dummy_tx_subindex': dummy_tx_s
        }

    def _get_dido_mask(self, device) -> {}:
        di_mask = 0
        do_mask = 0

        if (len(device['slots']) != 0):
            for module in self.device_info['modules']:
                if (module['module_ident'] == device['slots'][0]):
                    if (module['do_mask'] != 0):
                        do_mask = module['do_mask']
                    else:
                        for rx_pdo in module['pdos']['rx']:
                            for entry in rx_pdo['entry']:
                                if (entry['index'] == 0x60fe) and (entry['subindex'] == 1):
                                    do_mask = 0xFFFFFFFF
                                    break
                            if (do_mask != 0):
                                break
                    if (module['di_mask'] != 0):
                        di_mask = module['di_mask']
                    else:
                        for tx_pdo in module['pdos']['tx']:
                            for entry in tx_pdo['entry']:
                                if (entry['index'] == 0x60fd) and (entry['subindex'] == 0):
                                    di_mask = 0xFFFFFFFF
                                    break
                            if (di_mask != 0):
                                break
                    break

        if (device['do_mask'] != 0):
            do_mask = device['do_mask']
        else:
            for rx_pdo in device['pdos']['rx']:
                for entry in rx_pdo['entry']:
                    if (entry['index'] == 0x60fe) and (entry['subindex'] == 1):
                        do_mask = 0xFFFFFFFF
                        break
                if (do_mask != 0):
                        break
        if (device['di_mask'] != 0):
            di_mask = device['di_mask']
        else:
            for tx_pdo in device['pdos']['tx']:
                for entry in tx_pdo['entry']:
                    if (entry['index'] == 0x60fd) and (entry['subindex'] == 0):
                        di_mask = 0xFFFFFFFF
                        break
                if (di_mask != 0):
                    break

        return {
            'do_mask':do_mask,
            'di_mask': di_mask
        }

    def _get_dido_mask_by_object(self, node) -> {}:
        di_mask = 0
        do_mask = 0
        objects = node.find('Profile/Dictionary/Objects')
        if (objects is not None):
            for object in objects.findall('Object'):
                if (self._parse_number(object.findtext('Index')) == 0x60fe):
                    do_mask = 0xFFFFFFFF
                elif (self._parse_number(object.findtext('Index')) == 0x60fd):
                    di_mask = 0xFFFFFFFF
        return {
            'do_mask':do_mask,
            'di_mask': di_mask
        }


def getSlaveVendorProduct(ec_master, ec_ring_position) -> {}:
    try:
        if RunInDebug:
            return {
            "vendor_id": int(DebugVendorId.replace('0x', ''), 16),
            "product_code": int(DebugProductCode.replace('0x', ''), 16),
            "revision_number": int(DebugRevisionNumber.replace('0x', ''), 16)
        }

        process = subprocess.run(f'ethercat slaves -v -m {ec_master} -p {ec_ring_position}', shell=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        out = process.stdout.decode('utf-8', errors='ignore')

        vendor_id = None
        product_code = None
        revision_number = None

        for line in out.split('\n'):
            line = line.strip()
            if line.startswith("Vendor Id:"):
                vendor_id = line.split(':')[1].strip()
            elif line.startswith("Product code:"):
                product_code = line.split(':')[1].strip()
            elif line.startswith("Revision number:"):
                revision_number = line.split(':')[1].strip()

        return {
            "vendor_id": int(vendor_id.replace('0x', ''), 16),
            "product_code": int(product_code.replace('0x', ''), 16),
            "revision_number": int(revision_number.replace('0x', ''), 16)
        }
    except Exception as e:
        print(e)
    return {}

def correctBitLength(slave_pdos, device_pdos):
    for rx_pdo in device_pdos['rx']:
        for entry in rx_pdo['entry']:
            for spdo in slave_pdos:
                if (spdo['index'] == entry['index']) and (spdo['subindex'] == entry['subindex']):
                    entry['bit_length'] = spdo['bit_length']
                    break

    for tx_pdo in device_pdos['tx']:
        for entry in tx_pdo['entry']:
            for spdo in slave_pdos:
                if (spdo['index'] == entry['index']) and (spdo['subindex'] == entry['subindex']):
                    entry['bit_length'] = spdo['bit_length']
                    break

def getSlavePdos(ec_master, ec_ring_position) -> []:
    try:
        if RunInDebug:
            return []

        process = subprocess.run(f'ethercat pdos -m {ec_master} -p {ec_ring_position}', shell=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        out = process.stdout.decode('utf-8', errors='ignore')

        pdo_entries = []
        pattern = r'PDO entry 0x([0-9a-fA-F]+):([0-9a-fA-F]+),\s*(\d+)\s*bit'

        lines = out.split('\n')
        current_pdo_type = None
        current_pdo_index = None

        for line in lines:
            line = line.strip()

            # 匹配PDO条目
            match = re.search(pattern, line)
            if match:
                index_hex = match.group(1)
                subindex_hex = match.group(2)
                bit_length = int(match.group(3))

                # 将十六进制字符串转换为整数
                index_int = int(index_hex, 16)
                subindex_int = int(subindex_hex, 16)

                pdo_entry = {
                    'index': index_int,
                    'subindex': subindex_int,
                    'bit_length': bit_length
                }

                pdo_entries.append(pdo_entry)

        return pdo_entries
    except Exception as e:
        print(e)
    return []

def getModules(ec_master, ec_ring_position) -> list:
    try:
        if RunInDebug:
            return []
        process = subprocess.run(f'ethercat upload -m {ec_master} -p {ec_ring_position} -t uint8 0xf050 0', shell=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        out = process.stdout.decode('utf-8')

        num = int(out.split(' ')[1])
        module_list = []
        for i in range(num):
            process = subprocess.run(f'ethercat upload -m {ec_master} -p {ec_ring_position} -t uint32 0xf050 {i+1}', shell=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
            out = process.stdout.decode('utf-8')
            module_list.append(int(out.split(' ')[1]))

        return module_list
    except Exception as e:
        print(e)
    return []

def getSlaveSyncInfo(ec_master, ec_ring_position) -> list:
    try:
        process = subprocess.run(f'ethercat cstruct -m {ec_master} -p {ec_ring_position}', shell=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        out = process.stdout.decode('utf-8')
        syncs = []
        pattern = r"\{(\d+),\s*(EC_DIR_\w+),\s*(\d+),\s*(?:NULL|slave_\w+\s*\+\s*\d+),\s*(EC_WD_\w+)\}"
        matches = re.findall(pattern, out)
        for match in matches:
            sync = {
                "index": int(match[0]),
                "dir": match[1],
                "n_pdos": int(match[2]),
                "watchdog_mode": match[3]
            }
            syncs.append(sync)
        return syncs

    except Exception as e:
        print(e)
    return []

def getRtuDeviceInfo(parser, device, module_list, ec_master, ec_ring_position) -> {}:
    pdo_entrys_rx =[]
    pdo_entrys_tx = []
    pdos_rx = []
    pdos_tx = []
    syncs = []
    sync_infos = getSlaveSyncInfo(ec_master, ec_ring_position)
    sm_counter = defaultdict(int)
    for rx_pdo in  device['pdos']['rx']:
        sm_counter[rx_pdo['sm']] += 1
        pdos_rx.append({
            'index' : hex(rx_pdo['index'])[2:],
            'n_entries' : len(rx_pdo['entry']),
            'desc': rx_pdo['name']
        })
        for entry in rx_pdo['entry']:
            adjusted_entry = {
                'index': hex(entry['index'])[2:],
                'subindex': entry['subindex'],
                'bit_length': entry['bit_length'],
                'desc': entry['desc'],
                'module': 0
            }
            pdo_entrys_rx.append(adjusted_entry)
    for tx_pdo in  device['pdos']['tx']:
        sm_counter[tx_pdo['sm']] += 1
        pdos_tx.append({
            'index' : hex(tx_pdo['index'])[2:],
            'n_entries' : len(tx_pdo['entry']),
            'desc': tx_pdo['name']
        })
        for entry in tx_pdo['entry']:
            adjusted_entry = {
                'index': hex(entry['index'])[2:],
                'subindex': entry['subindex'],
                'bit_length': entry['bit_length'],
                'desc': entry['desc'],
                'module': 0
            }
            pdo_entrys_tx.append(adjusted_entry)
    if len(module_list) != 0:
        for i in range(len(module_list)):
            for module in parser.device_info['modules']:
                if (module['module_ident'] == module_list[i]):
                    index_offset = i * device['slot_index_increment']
                    pdo_offset = i * device['slot_pdo_increment']
                    for rx_pdo in module['pdos']['rx']:
                        sm_counter[rx_pdo['sm']] += 1
                        pdos_rx.append({
                            'index' : hex(rx_pdo['index'] + pdo_offset)[2:],
                            'n_entries' : len(rx_pdo['entry']),
                            'desc': rx_pdo['name']
                        })
                        for entry in rx_pdo['entry']:
                            adjusted_entry = {
                                'index': hex(entry['index'] + index_offset)[2:],
                                'subindex': entry['subindex'],
                                'bit_length': entry['bit_length'],
                                'desc': entry['desc'],
                                'module': i+1
                            }
                            pdo_entrys_rx.append(adjusted_entry)
                    for tx_pdo in module['pdos']['tx']:
                        sm_counter[tx_pdo['sm']] += 1
                        pdos_tx.append({
                            'index' : hex(tx_pdo['index'] + pdo_offset)[2:],
                            'n_entries' : len(tx_pdo['entry']),
                            'desc': tx_pdo['name']
                        })
                        for entry in tx_pdo['entry']:
                            adjusted_entry = {
                                'index': hex(entry['index'] + index_offset)[2:],
                                'subindex': entry['subindex'],
                                'bit_length': entry['bit_length'],
                                'desc': entry['desc'],
                                'module': i+1
                            }
                            pdo_entrys_tx.append(adjusted_entry)
                    break
    pdos = pdos_rx + pdos_tx
    pdo_entrys = pdo_entrys_rx + pdo_entrys_tx
    for i in range(len(sync_infos)):
        syncs.append({
            "index": sync_infos[i]['index'],
            "dir": sync_infos[i]['dir'],
            "n_pdos": sm_counter[str(i)],
            "watchdog_mode": sync_infos[i]['watchdog_mode']
        })
    return {
        'pdo_entrys': pdo_entrys,
        'pdos': pdos,
        'syncs': syncs
    }

def getRtuDataType(desc, bitlen, direct) -> str:
    text_lower = desc.lower()
    channel_type = ''
    ad_pattern = re.compile(r'\b(ad)\b|\b(analog\s*input)\b|\b(analoginput)\b|\b(analog)\b')
    da_pattern = re.compile(r'^(?!.*data).*(\b(da)\b|\b(analog\s*output)\b|\b(analogoutput)\b|\b(analog)\b)')
    di_pattern = re.compile(r'\b(di[\s_]?\d+[pn]?|di)\b|\b(input\s*\d+|input)\b|\b(in\s*\d+|in)\b|\b(tin\s*\d+|tin)|channel\s\d+')
    do_pattern = re.compile(r'\b(do[\s_]?\d+[pn]?|do)\b|\b(output\s*\d+|output)\b|\b(out\s*\d+|out)\b|\b(tout\s*\d+|tout)|channel\s\d+')
    if(direct == 'rx'):
        if da_pattern.search(text_lower) and not re.search(r'data', text_lower):
            channel_type = 'DA'
        elif do_pattern.search(text_lower) and not re.search(r'\bpdo\b', text_lower):
            channel_type = "DO"
        else:
            channel_type = "CTRL"
    else:
        if ad_pattern.search(text_lower):
            channel_type = 'AD'
        elif di_pattern.search(text_lower):
            channel_type = "DI"
        else:
            channel_type = "STATUS"
    return f"{channel_type}_{bitlen}bit"


def getRtuDriveInfo(parser, device) -> []:
    module_type = []
    data = []
    desc = []
    for rx_pdo in device['pdos']['rx']:
        for entry in rx_pdo['entry']:
            data.append(getRtuDataType(entry['desc'], entry['bit_length'], 'rx'))
            desc.append(entry['desc'])
    for tx_pdo in device['pdos']['tx']:
        for entry in tx_pdo['entry']:
            data.append(getRtuDataType(entry['desc'], entry['bit_length'], 'tx'))
            desc.append(entry['desc'])
    module_type.append({
        'module_name': device['name'],
        'data' : data,
        'desc': desc
    })
    for module in parser.device_info['modules']:
        data = []
        desc = []
        bit_len_ok = True
        for rx_pdo in module['pdos']['rx']:
            for entry in rx_pdo['entry']:
                if (entry['bit_length'] not in [1,8,16,32,64]):
                    bit_len_ok = False
                    print(f"Unsupported bit length {entry['bit_length']} in module {module['name']}")
                    break
                data.append(getRtuDataType(entry['desc'], entry['bit_length'], 'rx'))
                desc.append(entry['desc'])
        for tx_pdo in module['pdos']['tx']:
            for entry in tx_pdo['entry']:
                if (entry['bit_length'] not in [1,8,16,32,64]):
                    bit_len_ok = False
                    print(f"Unsupported bit length {entry['bit_length']} in module {module['name']}")
                    break
                data.append(getRtuDataType(entry['desc'], entry['bit_length'], 'tx'))
                desc.append(entry['desc'])
        if not bit_len_ok:
            continue
        module_type.append({
            'module_name': module['name'],
            'data' : data,
            'desc': desc
        })
    return module_type

def getRtuInitInfo(parser, device, module_list, ec_master, ec_ring_position) -> {}:
    init_cmd = []
    mdp_init_cmd = []
    for cmds in device['init_cmds']:
        if (int(cmds['bit_size']) > 64):
            continue
        init_cmd.append({
            'index' : hex(cmds['index'])[2:],
            "subindex" : cmds['subindex'],
            "data" : cmds['data'],
            "data_size" : int(cmds['bit_size'] / 8),
            "desc" : cmds['comment']
        })
    ident_list = getConfigModuleIdentList(ec_master, ec_ring_position)
    if (len(module_list) != 0) and (ident_list != -1):
        mdp_init_cmd.append({
            'index' : "f030",
            "subindex" : 0,
            "data" : 0,
            "data_size" : 1,
            "desc" : 'Clear Module Ident List'
        })
        for i in range(len(module_list)):
            for module in parser.device_info['modules']:
                if (module['module_ident'] == module_list[i]):
                    index_offset = i * device['slot_index_increment']
                    for cmds in module['init_cmds']:
                        if (int(cmds['bit_size']) > 64):
                            continue
                        init_cmd.append({
                            'index' : hex(cmds['index'] + index_offset)[2:],
                            "subindex" : cmds['subindex'],
                            "data" : cmds['data'],
                            "data_size" : int(cmds['bit_size'] / 8),
                            "desc" : cmds['comment']
                        })
                    mdp_init_cmd.append({
                        'index' : "f030",
                        "subindex" : i+1,
                        "data" : module_list[i],
                        "data_size" : 4,
                        "desc" : module['name']
                    })
        mdp_init_cmd.append({
            'index' : "f030",
            "subindex" : 0,
            "data" : len(module_list),
            "data_size" : 1,
            "desc" : 'Configured Module Ident List'
        })

    return {
        'init_cmd' : mdp_init_cmd + init_cmd
    }

def getRtuMapInfo(parser, device, module_list, pdo_entrys) -> {}:
    modules = []
    dev = {
        'module' : device['name'],
        'mapping':[]
    }

    for module in module_list:
        for module_info in parser.device_info['modules']:
            if (module_info['module_ident'] == module):
                m = {
                    'module' : module_info['name'],
                    'mapping':[]
                }
                modules.append(m)
                break
    for i in range(len(pdo_entrys)):
        if(pdo_entrys[i]['module']== 0):
            dev['mapping'].append(i)
        else:
            m = pdo_entrys[i]['module']-1
            for j in range(len(module_list)):
                if (j == m):
                    modules[j]['mapping'].append(i)
                    break
    if (len(dev['mapping']) != 0):
        modules.insert(0, dev)
    return {
        'module_list' : modules
    }

def getRtuXmlInfo(xml_path, ec_master, ec_ring_position) -> {}:
    try:
        parser = ESIParser(xml_path)
        parser.parse_vendor()
        parser.parse_devices()
        parser.parse_modules()

        target = getSlaveVendorProduct(ec_master, ec_ring_position)
        match_xml = False
        for device in parser.device_info['devices']:
            if(target['vendor_id'] == parser.device_info['vendor']['id']) and (target['product_code'] == device['product_code']) and (target['revision_number'] == device['revision_number']):
                match_xml = True
                slave_pdos = getSlavePdos(ec_master, ec_ring_position)
                correctBitLength(slave_pdos, device['pdos'])
                module_list = []
                if(device['slot_index_increment'] != 0) or (device['slot_pdo_increment'] != 0):
                    module_list = getModules(ec_master, ec_ring_position)
                rtu_device = getRtuDeviceInfo(parser, device, module_list, ec_master, ec_ring_position)
                rtu_drive = getRtuDriveInfo(parser, device)
                rtu_init = getRtuInitInfo(parser, device, module_list, ec_master, ec_ring_position)
                rtu_map = getRtuMapInfo(parser, device, module_list, rtu_device['pdo_entrys'])
                return {
                    'rtu_driver': {
                        'module_type' : rtu_drive
                    },
                    'rtu_device': {
                        'vendor_id': hex(parser.device_info['vendor']['id'])[2:],
                        'product_code': hex(device['product_code'])[2:],
                        'pdo_entrys': rtu_device['pdo_entrys'],
                        'pdos': rtu_device['pdos'],
                        'syncs': rtu_device['syncs']
                    },
                    'rtu':{
                        'module_list' : rtu_map['module_list'],
                        'init_cmd' : rtu_init['init_cmd'],
                        'assign_activate' : getAssignActivate(ec_master, ec_ring_position)
                    }
                }
        if not match_xml:
            raise Exception("XML不匹配，请核对XML中是否包含连接设备的Vendor ID: {}, Product Code: {}, Revision Number: {}".format(hex(target['vendor_id']), hex(target['product_code']), hex(target['revision_number'])))
    except Exception as e:
        logging.exception(e)
        raise e

    return {}

def getServoXmlInfo(xml_path, ec_master, ec_ring_position) -> {}:
    try:
        parser = ESIParser(xml_path)
        parser.parse_vendor()
        parser.parse_servo_devices()
        parser.parse_servo_modules()

        target = getSlaveVendorProduct(ec_master, ec_ring_position)
        match_xml = False
        for device in parser.device_info['devices']:
            if(target['vendor_id'] == parser.device_info['vendor']['id']) and (target['product_code'] == device['product_code']) and (target['revision_number'] == device['revision_number']):
                match_xml = True
                dummy = parser._get_dummy(device)
                dummy_rx_index = []
                dummy_tx_index = []
                dummy_rx_subindex = []
                dummy_tx_subindex = []
                for index in dummy['dummy_rx_index']:
                    dummy_rx_index.append(hex(index)[2:])
                for index in dummy['dummy_tx_index']:
                    dummy_tx_index.append(hex(index)[2:])
                for index in dummy['dummy_rx_subindex']:
                    dummy_rx_subindex.append(hex(index)[2:])
                for index in dummy['dummy_tx_subindex']:
                    dummy_tx_subindex.append(hex(index)[2:])
                supported_drive_mode = getSupportMode(ec_master, ec_ring_position)
                if(supported_drive_mode == -1):
                    supported_drive_mode = 0
                sync_infos = getSlaveSyncInfo(ec_master, ec_ring_position)
                watchdog  = True
                if (len(sync_infos) == 4):
                    if(sync_infos[2]['watchdog_mode'] == 'EC_WD_DISABLE'):
                        watchdog  = False
                mask = parser._get_dido_mask(device)
                do_mask = mask['do_mask']
                di_mask = mask['di_mask']
                if (do_mask == 0):
                    do_mask = getDigitalOutputMask(ec_master, ec_ring_position)
                if (di_mask == 0):
                    di_mask = getDigitalInputMask(ec_master, ec_ring_position)
                return {
                    'servo_driver': {
                        'vendor_id': hex(parser.device_info['vendor']['id'])[2:],
                        'product_code': hex(device['product_code'])[2:],
                        'motor_num': device['motor_num'],
                        'dummy_rx' : dummy_rx_index,
                        'dummy_tx' : dummy_tx_index,
                        'dummy_rx_subindex' : dummy_rx_subindex,
                        'dummy_tx_subindex' : dummy_tx_subindex,
                        "error_code_map":[],
                        'supported_drive_mode': supported_drive_mode,
                        'digital_output_mask' : 0,
                        'digital_input_mask' : di_mask,
                        'watchdog': watchdog
                    },
                    'servo':{
                        'assign_activate' : getAssignActivate(ec_master, ec_ring_position)
                    }
                }
        if not match_xml:
            raise Exception("XML不匹配，请核对XML中是否包含连接设备的Vendor ID: {}, Product Code: {}, Revision Number: {}".format(hex(target['vendor_id']), hex(target['product_code']), hex(target['revision_number'])))
    except Exception as e:
        logging.exception(e)
        raise e

    return {}

if __name__ == '__main__':
    # RunInDebug = True
    # DebugVendorId = '0x9a2'
    # DebugProductCode = '0x1'
    # DebugRevisionNumber = '0x1'
    
    # salves = dumpsSlaves()
    # print('-----------------')
    # struct = dumpsCstruct()
    # print('-----------------')
    # mode = getSupportMode(0,0)
    # print(mode)
    # print('-----------------')

    # info = getRtuXmlInfo('CIB-FDIO-MC32.xml', 0, 0)
    # info = getServoXmlInfo('SV630(EOE)_1Axis_v16_0304.xml', 0, 0)
    # print(json.dumps(info, indent=4))
    pass