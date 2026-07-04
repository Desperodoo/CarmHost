#pragma once
#include <cstdint>
#include <cstring>

#ifdef _WIN32
//! do not change the order of these includes
#define NOMINMAX //? define this to fix micro max conflict
#include <SDKDDKVer.h>
#include <stdlib.h>
#include <tchar.h>
#include <Windows.h>
#include <winioctl.h>
#include <SetupAPI.h>
#include "win_driver/Public.h"
#endif

#define IVSH_MAX_IRQ_NUM 8
#define IVSH_MAX_PEER_NUM 8
#define IVSH_BAR0_SIZE 256
#define IVSH_REG_IVPOSITION 0x08
#define IVSH_REG_DOORBELL 0x0C

#define IVSH_NSEC_PER_SEC 1000000000L
#define IVSH_GETTIME_THRESHOLD 1000L
#define IVSH_GETTIME_RETRY_N 2
#define NSEC_PER_SEC (1000000000L)

namespace carm
{
    struct UIOIRQData
    {
        int fd = 0;     // UIO 设备文件描述符
        int vector = 0; // 中断向量
    };

    // 设备上下文结构体
    struct IvshmemDevContext
    {
        void *pShmem = nullptr; // 共享内存映射地址
        uint32_t shmemSize = 0; // 共享内存大小

        // 暂时不进行内存管理，直接offset进行地址偏移，方便调试
        size_t offset = 0;

#ifdef _WIN32
        HANDLE devHandle = INVALID_HANDLE_VALUE;                                     // 设备句柄
        UIOIRQData irqData;                                                          // 中断数据
        operator bool() const noexcept { return devHandle != INVALID_HANDLE_VALUE; } // 设备是否已打开
#else
        bool opened = false; // 设备是否已打开
        int uioNr = 0;       // UIO 设备编号

        int fdBAR0 = -1;          // BAR0 文件描述符
        uint32_t *pReg = nullptr; // BAR0 寄存器映射地址

        int fdBAR2 = -1; // BAR2 文件描述符

        int fdUioDev = -1;                                // UIO 设备文件描述符
        int fdIrqEvent = -1;                              // 中断事件文件描述符
        operator bool() const noexcept { return opened; } // 设备是否已打开
#endif
    };

    class IvshmemDriver
    {
    private:
        IvshmemDevContext ctx;
#ifdef WIN32
        IVSHMEM_EVENT tickEv;
#endif

    public:
        void ivshmem_open(const uint32_t uioNr, bool create = false);

        int ivshmem_read();

        int ivshmem_write();

        void ivshmem_ring_doorbell(const uint16_t peerID = 0, const uint16_t vector = 0);

        void ivshmem_read_doorbell(uint16_t &peerID, uint16_t &vector);

        inline IvshmemDevContext context() const { return ctx; }

        static IvshmemDriver &getInstance()
        {
            static IvshmemDriver instance;
            return instance;
        }

    private:
        IvshmemDriver() = default;
        ~IvshmemDriver() { _close(); }
        IvshmemDriver(const IvshmemDriver &) = delete;
        IvshmemDriver &operator=(const IvshmemDriver &) = delete;

        // 由构造和析构函数管理共享内存的打开和关闭
        void _close();
        long _get_size(const int uioNr);
        uint32_t _get_peer_id();

#ifdef _WIN32
        PSP_DEVICE_INTERFACE_DETAIL_DATA _enumerate_devices();
#endif
    };
} // namespace carm
