/**
 * @file Public.h
 * @author wangshuai10799 (wangshuai10799@cvte.com)
 * @brief 文件定义了 IVSHMEM (Inter-VM Shared Memory) 驱动程序的公共接口，供应用程序与驱动程序交互使用
 *      这个头文件定义了应用程序开发者与 IVSHMEM 驱动程序交互所需的全部接口细节，提供了虚拟机间共享内存、事件通知和门铃机制的功能接口
 * @version 0.1
 * @date 2025-03-25
 * 
 * @copyright Copyright (c) 2025
 * 
 */
#pragma once
#include <initguid.h>

// 定义了一个设备接口 GUID，用于应用程序识别和连接到 IVSHMEM 设备
DEFINE_GUID (GUID_DEVINTERFACE_IVSHMEM,
    0xdf576976,0x569d,0x4672,0x95,0xa0,0xf5,0x7e,0x4e,0xa0,0xb2,0x10);
// {df576976-569d-4672-95a0-f57e4ea0b210}

typedef UINT16 IVSHMEM_PEERID; // 标识虚拟机对等体的ID
typedef UINT64 IVSHMEM_SIZE;   // 表示共享内存区域的大小

#define IVSHMEM_CACHE_NONCACHED     0
#define IVSHMEM_CACHE_CACHED        1
#define IVSHMEM_CACHE_WRITECOMBINED 2

/*
    用于内存映射配置的输入结构
    This structure is for use with the IOCTL_IVSHMEM_REQUEST_MMAP IOCTL
*/
typedef struct IVSHMEM_MMAP_CONFIG
{
    UINT8 cacheMode; // the caching mode of the mapping, see IVSHMEM_CACHE_* for options
}
IVSHMEM_MMAP_CONFIG, *PIVSHMEM_MMAP_CONFIG;

/*
    内存映射操作的输出结构
    This structure is for use with the IOCTL_IVSHMEM_REQUEST_MMAP IOCTL
*/
typedef struct IVSHMEM_MMAP
{
    IVSHMEM_PEERID peerID;  // our peer id
    IVSHMEM_SIZE   size;    // the size of the memory region
    PVOID          ptr;     // pointer to the memory region
    UINT16         vectors; // the number of vectors available
}
IVSHMEM_MMAP, *PIVSHMEM_MMAP;

/*
    用于触发门铃通知的结构
    This structure is for use with the IOCTL_IVSHMEM_RING_DOORBELL IOCTL
*/
typedef struct IVSHMEM_RING
{
    IVSHMEM_PEERID peerID;  // the id of the peer to ring
    UINT16         vector;  // the ring_doorbell to ring
}
IVSHMEM_RING, *PIVSHMEM_RING;

/*
    用于注册事件的结构
   This structure is for use with the IOCTL_IVSHMEM_REGISTER_EVENT IOCTL

   Please Note:
     - The IVSHMEM driver has a hard limit of 32 events.
     - Events that are singleShot are released after they have been set.
     - At this time repeating events are only released when the driver device
       handle is closed, closing the event handle doesn't release it from the
       drivers list. While this won't cause a problem in the driver, it will
       cause you to run out of event slots.
 */
#ifdef WIN_X86
// win32 下，对齐到 24 bytes
#pragma pack(push, 4)
typedef struct IVSHMEM_EVENT
{
    UINT16  vector;     // the vector that triggers the event
    void *_1;           // memory align, 4 bytes
    HANDLE  event;      // the event to trigger
    void *_2;           // memory align, 4 bytes
    BOOLEAN singleShot; // set to TRUE if you want the driver to only trigger this event once
    void *_3;           // memory align, 4 bytes
}
IVSHMEM_EVENT, *PIVSHMEM_EVENT;
#pragma pack(pop)
#else
typedef struct IVSHMEM_EVENT
{
    UINT16  vector;     // the vector that triggers the event
    HANDLE  event;      // the event to trigger
    BOOLEAN singleShot; // set to TRUE if you want the driver to only trigger this event once
}
IVSHMEM_EVENT, *PIVSHMEM_EVENT;
#endif

/**
 * @brief 这些 IOCTL 代码定义了应用程序可发送到驱动程序的控制指令，与之前分析的 Queue.c 中的处理函数一一对应。KMAP 变体专门用于内核模式映射
 * 
 * CTL_CODE 是 Windows 驱动开发中用于创建 IOCTL 代码的宏，它接受四个关键参数：
 * 
 *    1. FILE_DEVICE_UNKNOWN 表示这个控制码适用于未定义特定类型的设备。Windows 定义了多种设备类型（如磁盘、串口等），但 IVSHMEM 是一种特殊的虚拟设备，因此使用通用类型。
 *
 *    2. 0x801 是此控制码的功能码，值 0x801 表明这是 IVSHMEM 驱动程序定义的第二个控制码（第一个是 0x800），用于区分不同的控制请求。
 *
 *    3. METHOD_BUFFERED 指定了 I/O 管理器应该如何在用户模式和内核模式之间传输数据。缓冲传输方法意味着系统会创建一个缓冲区，将用户模式输入数据复制到这个缓冲区，然后内核模式驱动程序处理完成后，再将结果复制回用户模式。这种方法简单安全，适合小量数据传输。
 *
 *    4. FILE_ANY_ACCESS 表明任何应用程序都可以发送这个 IOCTL 请求，无需特殊权限。
 * 
 */
#define IOCTL_IVSHMEM_REQUEST_PEERID CTL_CODE(FILE_DEVICE_UNKNOWN, 0x800, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_IVSHMEM_REQUEST_SIZE   CTL_CODE(FILE_DEVICE_UNKNOWN, 0x801, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_IVSHMEM_REQUEST_MMAP   CTL_CODE(FILE_DEVICE_UNKNOWN, 0x802, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_IVSHMEM_RELEASE_MMAP   CTL_CODE(FILE_DEVICE_UNKNOWN, 0x803, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_IVSHMEM_RING_DOORBELL  CTL_CODE(FILE_DEVICE_UNKNOWN, 0x804, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_IVSHMEM_REGISTER_EVENT CTL_CODE(FILE_DEVICE_UNKNOWN, 0x805, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_IVSHMEM_REQUEST_KMAP   CTL_CODE(FILE_DEVICE_UNKNOWN, 0x806, METHOD_BUFFERED, FILE_ANY_ACCESS)
