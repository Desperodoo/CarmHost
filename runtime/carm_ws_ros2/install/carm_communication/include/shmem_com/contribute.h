#pragma once
#include <cstring>
#include <cstdint>

namespace carm
{
	constexpr uint32_t SHMEM_TIMEOUT = 50;							   // client 超时周期
	constexpr uint32_t SHMEM_MAX_CLIENT_NUM = 16;					   // 最大可通讯的客户端数量
	constexpr uint32_t SHMEM_COMMUNICATE_BLOCK_SIZE = 1024 * 1024 * 1; // 客户端和服务端通信的缓存区大小，分读/写两个区，一个区 1 M

	//* 通过以下变量的声明来明确共享内存区域划分
	constexpr uint32_t SHMEM_CONTROL_AREA_SIZE = 1024 * 1024 * 2;											  // 共享内存控制信息存储区域大小，从mmap的起始地址开始
	constexpr uint32_t SHMEM_BROADCAST_AREA_SIZE = 1024 * 1024 * 32;										  // 用来广播数据的区域，服务端（创建并管理共享内存的进程，只允许存在一个）写，客户端读（可多个）
	constexpr uint32_t SHMEM_COMMUNICATE_AREA_SIZE = 2 * SHMEM_COMMUNICATE_BLOCK_SIZE * SHMEM_MAX_CLIENT_NUM; // C/S 用来全双工通信的区域
	constexpr uint32_t SHMEM_HEAP_SIZE = 1024 * 1024 * 64;													  // 共享内存堆区域，配置到 alloc 中，用于配置动态内存
	//* acrn ivshmem 的大小为 512MB，后续的内存暂时保留

	enum class ShmemPeerID : uint16_t // 共享内存的 peer id
	{
		ServiceVM = 0,
		WinVM = 1,
		RTVM = 2,
	};
	enum class ShmemIVector : uint16_t // 中断向量
	{
		Tick = 0, // server 周期性发送 tick 中断给 client
	};

#pragma pack(push, 4)	// 内存补齐类型，默认4字节补齐，只对齐共享内存上读写的数据结构体
	template<size_t N>
	class MemoryAlign {
		uint32_t align[N] = { 0 }; // 4 字节对齐
	};

#ifdef WIN_X86
#define SHMEM_MEMORY_ALIGN(N) MemoryAlign<1> _##N; // x86 指针内存补齐
#else
#define SHMEM_MEMORY_ALIGN(N)
#endif

	/**
	 * @brief 存储 client 连接信息的结构体
	 *
	 */
	struct ClientControlInfo
	{
		// sizeof = 16 in x64; = 12 in x86 with pack 8
		// sizeof = 16 in x64; = 12 in x86 with pack 4
		void* addr = nullptr; // client 用来和 sever 通信的地址
		SHMEM_MEMORY_ALIGN(1);// x86 补齐
		volatile uint32_t count = 0;   // client 心跳计数
		volatile int pid = 0;          // client 进程 id
	};
	//static_assert(sizeof(ClientControlInfo) == 16, "memory align error");

	/**
	 * @brief 一下结构体用来存储服务端的共享内存，需要写入共享内存
	 *
	 */
	struct ControlArea
	{
		// sizeof = 280 in x64; = 208 in x86 with pack 8
		// sizeof = 276 in x64; = 208 in x86 with pack 4
		volatile void* start = nullptr;                      // 服务端共享内存的起始地址
		SHMEM_MEMORY_ALIGN(1);								 // x86 补齐
		volatile uint32_t max_size = 0;                      // 共享内存的最大大小
		volatile uint32_t client_num = 0;                    // 当前连接的 client 数量
		volatile uint32_t msg_mask = 0;                      // 消息收发的标志, 高16位：服务端写标志，低16位：客户端写标志
		volatile uint32_t count = 0;                         // 服务端计数，用于和客户端同步
		// sizeof = 256 in x64; = 192 in x86 with pack 8
		// sizeof = 256 in x64; = 192 in x86 with pack 4
		ClientControlInfo client_info[SHMEM_MAX_CLIENT_NUM]; // 存储 client 连接信息的数组
	};
	static_assert(sizeof(ControlArea) == 280, "memory align error");
	static_assert(sizeof(ClientControlInfo) == 16, "memory align error");
#pragma pack(pop)
}
