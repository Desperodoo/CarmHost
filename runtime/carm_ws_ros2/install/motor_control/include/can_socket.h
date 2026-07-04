#ifndef CAN_SOCKET_H
#define CAN_SOCKET_H

#include <functional>
#include <linux/can/raw.h>
#include <string>
#define Motor_id uint32_t

#pragma pack(1)
typedef struct {
  uint8_t FrameHeader;
  uint8_t CMD; // 命令 0x00: 心跳
  //     0x01: receive fail 0x11: receive success
  //     0x02: send fail 0x12: send success
  //     0x03: set baudrate fail 0x13: set baudrate success
  //     0xEE: communication error 此时格式段为错误码
  //     8: 超压 9: 欠压 A: 过流 B: MOS过温 C: 电机线圈过温 D: 通讯丢失 E: 过载
  uint8_t canDataLen : 6; // 数据长度
  uint8_t canIde : 1;     // 0: 标准帧 1: 扩展帧
  uint8_t canRtr : 1;     // 0: 数据帧 1: 远程帧
  uint32_t canId;         // 电机反馈的ID
  uint8_t canData[8];
  uint8_t frameEnd; // 帧尾
} can_receive_frame;

typedef struct {
  uint8_t FrameHeader[2] = {0x55, 0xAA}; // 帧头
  uint8_t FrameLen = 0x1e;               // 帧长
  uint8_t CMD = 0x03; // 命令 1：转发CAN数据帧 2：PC与设备握手，设备反馈OK 3:
                      // 非反馈CAN转发，不反馈发送状态
  uint32_t sendTimes = 1;     // 发送次数
  uint32_t timeInterval = 10; // 时间间隔
  uint8_t IDType = 0;         // ID类型 0：标准帧 1：扩展帧
  uint32_t canId = 0x01;      // CAN ID 使用电机ID作为CAN ID
  uint8_t frameType = 0;      // 帧类型 0： 数据帧 1：远程帧
  uint8_t len = 0x08;         // len
  uint8_t idAcc = 0;
  uint8_t dataAcc = 0;
  uint8_t data[8] = {0};
  uint8_t crc = 0; // 未解析，任意值

  void modify(const Motor_id id, const uint8_t *send_data) {
    canId = id;
    std::copy(send_data, send_data + 8, data);
  }

} can_send_frame;
#pragma pack()

/**
 * @brief serial的数据帧转换成can数据帧
 * @param can_send_frame、can_frame
 */
void serial_conver_can(can_send_frame &serial, can_frame &can);

/**
 * @brief can接收到的数据帧转换成serial数据帧
 * @param can_receive_frame
 */
void can_conver_serial(can_receive_frame &serial, can_frame &can);

/**
 * @brief 打印一帧CAN数据，用于调试
 * @param frame CAN帧
 */
void printCanFrame(const struct can_frame &frame);

/**
 * @brief SocketCAN 异常类，用于处理CAN操作中的错误
 */
class CanException : public std::exception {
public:
  explicit CanException(const std::string &message) : msg_(message) {}
  virtual const char *what() const noexcept override { return msg_.c_str(); }

private:
  std::string msg_;
};

/**
 * @brief SocketCAN C++ 封装类
 * 提供CAN接口的打开、关闭、读取、写入等功能
 */
class CanSocket {
public:
  /**
   * @brief 构造函数
   */
  CanSocket();

  /**
   * @brief 析构函数，自动关闭连接
   */
  ~CanSocket();

  /**
   * @brief 打开CAN接口
   * @param interface CAN接口名，如 "can0", "vcan0"
   * @param non_blocking 是否使用非阻塞模式，默认为阻塞模式
   * @throw CanException 当打开失败时抛出异常
   */
  void open(const std::string &interface, bool non_blocking = false);

  /**
   * @brief 关闭CAN接口
   */
  void close();

  /**
   * @brief 检查CAN接口是否已打开
   * @return true 已打开，false 未打开
   */
  bool isOpen() const;

  /**
   * @brief 写入一帧CAN数据
   * @param frame 要发送的CAN帧
   * @return 成功写入的字节数
   * @throw CanException 当写入失败时抛出异常
   */
  ssize_t write(const can_frame &frame);

  /**
   * @brief 写入CAN数据（便捷方法）
   * @param can_id CAN帧ID
   * @param data 数据指针
   * @param len 数据长度(0-8)
   * @param is_extended 是否为扩展帧，默认为标准帧
   * @return 成功写入的字节数
   * @throw CanException 当写入失败时抛出异常
   */
  ssize_t write(canid_t can_id, const uint8_t *data, long unsigned int len,
                bool is_extended = false);

  /**
   * @brief 读取一帧CAN数据（阻塞模式）
   * @param frame 用于存储读取到的CAN帧
   * @param timeout_ms 超时时间(毫秒)，0表示无限等待，默认无限等待
   * @return 成功读取的字节数，超时返回0，错误返回-1
   * @throw CanException 当读取失败时抛出异常
   */
  ssize_t read(can_frame &frame, int timeout_ms = 0);

  /**
   * @brief 设置CAN过滤器
   * @param filters 过滤器数组
   * @param count 过滤器数量
   * @return 成功设置返回true，失败返回false
   */
  bool setFilter(const can_filter *filters, size_t count);

  /**
   * @brief 清除所有CAN过滤器（接收所有帧）
   * @return 成功清除返回true，失败返回false
   */
  bool clearFilter();

  /**
   * @brief 获取CAN接口错误状态
   * @param[out] error_state 错误状态标志
   * @return 成功获取返回true，失败返回false
   */
  bool getErrorState(can_err_mask_t &error_state);

private:
  int socket_fd_;         // CAN套接字文件描述符
  std::string interface_; // CAN接口名

  // 禁止拷贝和赋值
  CanSocket(const CanSocket &) = delete;
  CanSocket &operator=(const CanSocket &) = delete;
};

#endif // CAN_SOCKET_H