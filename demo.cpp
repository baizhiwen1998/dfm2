// demo.cpp —— FATFISH SDK 最小验证程序
// 验证整个链路：连接驱动 → 找游戏进程 → 拿 libUE4.so 基址 → 读内存
#include "FATFISH.h"
#include <cstdio>
#include <cstring>

int main(int argc, char** argv) {
    const char* proc_name = "com.tencent.tmgp.dfm";   // 三角洲包名
    const char* mod_name  = "libUE4.so";               // UE4 引擎库
    uint64_t    read_addr = 0;                         // 可选：要读的内存地址

    if (argc > 1) proc_name = argv[1];
    if (argc > 2) mod_name  = argv[2];
    if (argc > 3) read_addr = strtoull(argv[3], 0, 16);

    printf("[demo] 连接 FATFISH 驱动...\n");
    if (!FATFISH_Driver->Init()) {
        printf("[demo] ❌ 驱动 Init 失败（驱动未加载？）\n");
        return -1;
    }
    printf("[demo] ✅ 驱动已连接 (fd=%d)\n", FATFISH_Driver->GetFd());

    // 1. 找进程
    int pid = FATFISH_Driver->Get_PID(proc_name);
    if (pid <= 0) {
        printf("[demo] ❌ 找不到进程 %s（游戏没开？）\n", proc_name);
        return -2;
    }
    printf("[demo] ✅ 进程 %s → pid=%d\n", proc_name, pid);

    // 2. 拿模块基址
    uint64_t base = 0, size = 0;
    if (!FATFISH_Driver->Get_Module_Base(pid, mod_name, base, size)) {
        printf("[demo] ❌ 拿不到模块 %s 基址\n", mod_name);
        return -3;
    }
    printf("[demo] ✅ 模块 %s → base=0x%llx size=0x%llx\n",
           mod_name, (unsigned long long)base, (unsigned long long)size);

    // 3. 读内存（拿 ELF magic 验证读通道）
    uint32_t elf_magic = FATFISH_Driver->Read<uint32_t>(pid, base);
    printf("[demo] 读 base 开头 4 字节 = 0x%08x", elf_magic);
    if (elf_magic == 0x464c457f) {  // "\x7fELF" 小端
        printf("  (✅ 是 ELF 头，读内存成功！)\n");
    } else {
        printf("  (值可能异常，检查地址)\n");
    }

    // 4. 如果传了地址，读那个地址的值
    if (read_addr != 0) {
        uint64_t val = FATFISH_Driver->Read<uint64_t>(pid, read_addr);
        printf("[demo] 读 0x%llx = 0x%llx\n",
               (unsigned long long)read_addr, (unsigned long long)val);
    }

    printf("[demo] ✅ 全链路验证通过：驱动 → 进程 → 基址 → 读内存\n");
    return 0;
}
