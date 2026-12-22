#ifndef FATFISH_H
#define FATFISH_H

#include <cstddef>
#include <string_view>

#ifndef ABI_H
#define ABI_H

#ifdef __KERNEL__
#include <linux/types.h>
#include <linux/ioctl.h>
#else
#include <stdint.h>
#include <sys/ioctl.h>
#endif

#define INSTALL_MAGIC1  0x44464D50
#define INSTALL_MAGIC2  0x504D4644

#define MEM_IOC_GET_PID          _IOWR('D', 1, struct mem_get_pid_req)
#define MEM_IOC_GET_MODULE_BASE  _IOWR('D', 2, struct mem_get_module_base_req)
#define MEM_IOC_READ             _IOWR('D', 3, struct mem_rw_req)
#define MEM_IOC_READ_CACHE       _IOWR('D', 5, struct mem_rw_req)
#define TOUCH_IOC_INIT           _IO('D', 6)
#define TOUCH_IOC_EVENT          _IOW('D', 7, struct touch_event_req)
#define MEM_IOC_GET_TLS          _IOWR('D', 8, struct mem_get_tls_req)
#define MEM_IOC_GET_THREAD_TID   _IOWR('D', 9, struct mem_get_thread_tid_req)
#define TOUCH_IOC_GET_STATUS     _IOR('D', 10, struct touch_status)
#define MEM_IOC_EXECUTE_PACGA    _IOWR('D', 12, struct mem_execute_pacga_req)
#define MEM_IOC_GET_MODULE_PATH  _IOWR('D', 13, struct mem_get_module_path_req)
#define DFM_IOCTL_HWB_INFO       _IOWR('D', 14, struct dfm_hwb_info_req)
#define DFM_IOCTL_HWB_SET        _IOW('D', 15, struct dfm_hwb_set_req)
#define DFM_IOCTL_HWB_READ       _IOWR('D', 16, struct dfm_hwb_read_req)
#define DFM_IOCTL_HWB_CLEAR      _IO('D', 17)
#define DFM_IOCTL_HWB_SLOTS      _IOWR('D', 22, struct dfm_hwb_slots_req)
#define MEM_IOC_GET_THREAD_STACK _IOWR('D', 18, struct mem_get_thread_stack_req)
#define MEM_IOC_GET_PIDS         _IOWR('D', 19, struct mem_get_pids_req)
#define TOUCH_IOC_INIT_V2        _IO('D', 20)
#define TOUCH_IOC_EVENT_V2       _IOW('D', 21, struct touch_event_req)
#define DFM_IOCTL_KGSL_SYNCSOURCE_PEEK \
    _IOWR('D', 23, struct dfm_kgsl_syncsource_peek_req)
#define MEM_IOC_GET_MODULE_BASE2 _IOWR('D', 24, struct mem_get_module_base2_req)
#define MEM_IOC_GET_THREAD_TIDS  _IOWR('D', 25, struct mem_get_thread_tids_req)
#define UDP_IOC_INIT             _IOW('D', 26, struct udp_cap_init_req)
#define UDP_IOC_READ             _IOWR('D', 27, struct udp_cap_read_req)
#define UDP_IOC_STOP             _IO('D', 28)
#define MEM_IOC_QUERY_MAPPING    _IOWR('D', 29, struct mem_query_mapping_req)
#define MEM_IOC_QUERY_ACCESS     _IOWR('D', 30, struct mem_query_access_req)
#define MEM_IOC_QUERY_SIGNAL     _IOWR('D', 31, struct mem_query_signal_req)
#define DFM_FILE_IOC_READ        _IOWR('D', 32, struct dfm_file_io_req)
#define DFM_FILE_IOC_WRITE       _IOWR('D', 33, struct dfm_file_io_req)
#define DFM_CRED_IOC_ACQUIRE_SF_GROUPS \
    _IOWR('D', 34, struct dfm_sf_groups_req)
#define DFM_IOCTL_KGSL_QUERY _IOWR('D', 35, struct dfm_kgsl_query_req)
#define MEM_IOC_OPEN_PROCESS_MEM _IOWR('D', 36, struct mem_open_process_mem_req)

#define MEM_PROCESS_MEM_IOC_ARM _IOW('D', 37, struct mem_process_mem_arm_req)
#define DFM_CPU_CLOCK_IOC_SET_TARGET \
    _IOW('D', 38, struct dfm_cpu_clock_target_req)

#define MEM_IOC_FUTEX_WAITERS     _IOWR('D', 39, struct dfm_futex_waiters_req)
#define MEM_IOC_FUTEX_VALIDATE    _IOW('D', 40, struct dfm_futex_validate_req)
#define UDP_IOC_BIND_FD           _IOWR('D', 41, struct udp_cap_bind_req)
#define MEM_IOC_CAPABILITIES      _IOWR('D', 42, struct dfm_capabilities_req)
#define UDP_IOC_READ_V2           _IOWR('D', 44, struct udp_cap_read_v2_req)
#define DFM_LOGD_READ_IOC_SET     _IOW('D', 45, struct dfm_logd_read_set_req)
#define DFM_LOGD_READ_IOC_STATUS  _IOWR('D', 46, struct dfm_logd_read_status_req)
#define DFM_LOGD_READ_ABI_VERSION 1U
#define DFM_LOGD_READ_HOOK_CONNECT (1U << 0)
#define DFM_LOGD_READ_HOOK_RECEIVE (1U << 1)
#define DFM_LOGD_READ_HOOK_SEND    (1U << 2)
#define DFM_LOGD_READ_HOOKS_ALL    7U

struct dfm_logd_read_set_req {
    uint32_t version;
    uint32_t restricted;
};

struct dfm_logd_read_status_req {
    uint32_t version;
    uint32_t restricted;
    int32_t init_error;
    uint32_t hooks;
    uint64_t denied_connects;
    uint64_t denied_receives;
    uint64_t denied_sends;
};

#define DFM_CAPABILITIES_ABI_VERSION 1U
#define DFM_CAP_FUTEX_THREADS    (1ULL << 0)
#define DFM_CAP_UDP_SOCKET_BIND  (1ULL << 1)
#define DFM_CAP_UDP_CAPTURE_V2   (1ULL << 2)
#define DFM_CAP_REQUIRED (DFM_CAP_FUTEX_THREADS | DFM_CAP_UDP_SOCKET_BIND | DFM_CAP_UDP_CAPTURE_V2)

struct dfm_capabilities_req {
    uint32_t abi_version;
    uint32_t out_abi_version;
    uint64_t out_features;
    uint64_t reserved[2];
};

#define DFM_FUTEX_ABI_VERSION 1U
#define DFM_FUTEX_MAX_THREADS 64U
#define DFM_FUTEX_WAIT 0U
#define DFM_FUTEX_WAKE 1U
#define DFM_FUTEX_WAIT_BITSET 9U
#define DFM_FUTEX_WAKE_BITSET 10U
#define DFM_FUTEX_PRIVATE_FLAG 128U
#define DFM_FUTEX_BITSET_MATCH_ANY 0xffffffffU

struct dfm_futex_thread {
    uint64_t x[31], sp, pc, tls, tpidrro;
    uint8_t v[32][16];
    uint32_t pstate, fpcr, fpsr;
    int32_t pid, tid;
    uint32_t reserved;
    uint64_t syscall_nr, args[6], identity, sequence, context_id;
};
struct dfm_futex_waiters_req {
    uint32_t version;
    int32_t pid;
    uint64_t address;
    uint32_t operation, bitset;
    uint64_t out_threads;
    uint32_t capacity, out_count;
    uint64_t reserved[2];
};
struct dfm_futex_validate_req {
    uint32_t version;
    int32_t pid;
    uint64_t snapshot;
    uint64_t reserved[2];
};

#define UDP_CAP_BIND_ABI_VERSION 1U
struct udp_cap_bind_req {
    uint32_t version;
    int32_t pid;
    int32_t target_fd;
    uint32_t flags;
    uint64_t out_generation;

    uint64_t out_cutover_ns;
    uint64_t reserved[2];
};
#define UDP_CAP_READ_ABI_VERSION 1U
#define UDP_CAP_STATE_RUNNING (1U << 0)
#define UDP_CAP_STATE_EXACT_BOUND (1U << 1)
struct udp_cap_read_v2_req {
    uint32_t version, reserved;
    uint64_t buf;
    uint32_t max_count, out_count;
    uint64_t overflow, captured, generation, cutover_ns;
    uint32_t out_flags, reserved2;
};

struct dfm_cpu_clock_target_req {
    int32_t pid;
};

#define MEM_PROCESS_MEM_ABI_VERSION 1U
#define MEM_PROCESS_MEM_IO_MAX 4096U

struct mem_open_process_mem_req {
    uint32_t version;
    int32_t pid;
    int32_t out_fd;
    uint32_t out_uid;
    uint64_t out_module_base;
    uint64_t out_module_size;
    uint64_t reserved;
};

struct mem_process_mem_arm_req {
    uint32_t version;
    uint32_t reserved;
    uint64_t got_addr;
    uint64_t original;
    uint64_t replacement;
    uint64_t delta_addr;
};

#define DFM_FILE_PATH_MAX    256U
#define DFM_FILE_IO_MAX      (4U * 1024U * 1024U)
#define DFM_FILE_WRITE_CREATE   (1U << 0)
#define DFM_FILE_WRITE_TRUNCATE (1U << 1)
#define DFM_SF_GROUPS_ABI_VERSION 1U
#define DFM_SF_GROUP_INPUT        (1U << 0)
#define DFM_SF_GROUP_INET         (1U << 1)
#define DFM_SF_GROUP_REQUIRED     (DFM_SF_GROUP_INPUT | DFM_SF_GROUP_INET)

#define MEM_MAPPING_F_READ       (1U << 0)
#define MEM_MAPPING_F_WRITE      (1U << 1)
#define MEM_MAPPING_F_EXEC       (1U << 2)
#define MEM_MAPPING_F_SHARED     (1U << 3)

struct mem_query_mapping_req {
    int32_t  pid;
    uint32_t flags;
    uint64_t addr;
    uint64_t out_phys_addr;
    uint64_t out_page_size;
    uint32_t out_flags;
    uint32_t reserved;
};

#define MEM_ACCESS_UNMAPPED   0U
#define MEM_ACCESS_RESIDENT   1U
#define MEM_ACCESS_NONRESIDENT 2U
#define MEM_ACCESS_UNSUPPORTED 3U
struct mem_query_access_req {
    int32_t pid;
    uint32_t flags;
    uint64_t addr;
    uint64_t out_start;
    uint64_t out_end;
    uint32_t out_permissions;
    uint32_t out_state;
};

struct mem_query_signal_req {
    int32_t tid;
    uint32_t signo;
    uint64_t out_handler;
    uint64_t out_flags;
    uint64_t out_restorer;
    uint64_t out_action_mask;
    uint64_t out_blocked;
    uint64_t out_alt_sp;
    uint64_t out_alt_size;
    uint32_t out_alt_flags;
    int32_t out_tgid;
};

#define DFM_HWB_MAX_POINTS  16U
#define DFM_HWB_MAX_RECORDS 64U
#define MEM_GET_PIDS_MAX     64U
#define MEM_GET_THREAD_TIDS_MAX 64U
#define MEM_THREAD_TID_F_ON_CPU  (1U << 0)
#define MEM_THREAD_TID_F_RUNNING (1U << 1)

#define DFM_KGSL_SYNCSOURCE_PEEK_ABI_VERSION 1U
#define DFM_KGSL_SYNCSOURCE_BACKEND_IDR_RCU  1U

#define DFM_HWB_TYPE_R  1U
#define DFM_HWB_TYPE_W  2U
#define DFM_HWB_TYPE_RW (DFM_HWB_TYPE_R | DFM_HWB_TYPE_W)
#define DFM_HWB_TYPE_X  4U

#define DFM_HWB_SNAPSHOT_ACTIVE         (1U << 0)
#define DFM_HWB_SNAPSHOT_TARGET_MISSING (1U << 1)

#define DFM_HWB_MAX_HW_SLOTS 16U
#define DFM_HWB_MAX_SLOT_EVENTS (DFM_HWB_MAX_HW_SLOTS * 2U)

#define DFM_HWB_SLOTS_F_PERF_CONTEXT   (1U << 0)
#define DFM_HWB_SLOTS_F_REGS_VALID     (1U << 1)
#define DFM_HWB_SLOTS_F_TARGET_RUNNING (1U << 2)
#define DFM_HWB_SLOTS_F_TRUNCATED      (1U << 3)

#define DFM_HWB_SLOT_F_VALID    (1U << 0)
#define DFM_HWB_SLOT_F_OCCUPIED (1U << 1)
#define DFM_HWB_SLOT_F_ENABLED  (1U << 2)
#define DFM_HWB_SLOT_F_PERF     (1U << 3)
#define DFM_HWB_SLOT_F_PTRACE   (1U << 4)
#define DFM_HWB_SLOT_F_DFM      (1U << 5)

#define DFM_HWB_EVENT_F_ENABLED   (1U << 0)
#define DFM_HWB_EVENT_F_ACTIVE    (1U << 1)
#define DFM_HWB_EVENT_F_PINNED    (1U << 2)
#define DFM_HWB_EVENT_F_EXCLUSIVE (1U << 3)
#define DFM_HWB_EVENT_F_PTRACE    (1U << 4)
#define DFM_HWB_EVENT_F_INHERITED (1U << 5)

#define DFM_HWB_SLOT_NONE 0xFFFFFFFFU

struct mem_get_pid_req {
    char name[256];
    int  out_pid;
};

struct mem_get_pids_req {
    char     name[256];
    uint32_t out_count;
    uint32_t out_total;
    int      out_pids[MEM_GET_PIDS_MAX];
};

struct mem_get_module_base_req {
    int      pid;
    char     name[256];
    uint64_t out_base;
    uint64_t out_size;
};

struct mem_get_module_base2_req {
    int      pid;
    uint32_t reserved;
    uint64_t max_vma_size;
    char     name[256];
    uint64_t out_base;
    uint64_t out_size;
};

struct mem_get_module_path_req {
    int  pid;
    char name[256];
    char out_path[256];
};

struct mem_rw_req {
    int      pid;
    uint64_t addr;
    uint64_t size;
    uint64_t buf;
};

struct touch_event_req {
    int slot;
    int x;
    int y;
    int down;
};

struct mem_get_tls_req {
    int      pid;
    uint64_t out_tls;
};

struct mem_get_thread_tid_req {
    int  pid;
    char comm[256];
    int  out_tid;
};

struct mem_thread_tid_info {
    int32_t  tid;
    uint32_t flags;
    uint64_t exec_ns;
};

struct mem_get_thread_tids_req {
    int      pid;
    uint32_t out_count;
    uint32_t out_total;
    uint32_t reserved;
    char     comm[256];
    struct mem_thread_tid_info out_threads[MEM_GET_THREAD_TIDS_MAX];
};

#define MEM_THREAD_STACK_NAMED 1
#define MEM_THREAD_STACK_TLS_VMA 2
struct mem_get_thread_stack_req {
    int      tid;
    int      out_named;
    uint64_t out_low;
    uint64_t out_high;
    uint64_t out_tls;
};

struct mem_execute_pacga_req {
    int      pid;
    int      out_supported;
    uint64_t data;
    uint64_t modifier;
    uint64_t out_result;
};

struct dfm_kgsl_syncsource_peek_req {
    int      kgsl_fd;
    uint32_t min_id;
    uint32_t flags;
    uint32_t abi_version;
    uint32_t out_id;
    uint32_t out_backend;
    uint32_t reserved[2];
};

#define DFM_KGSL_SYNCSOURCE_PEEK_FAIL_FILE_IDENTITY   1U
#define DFM_KGSL_SYNCSOURCE_PEEK_FAIL_NOT_KGSL_FILE   2U
#define DFM_KGSL_SYNCSOURCE_PEEK_FAIL_RUNTIME_SYMBOLS 3U
#define DFM_KGSL_SYNCSOURCE_PEEK_FAIL_CREATE_LAYOUT   4U
#define DFM_KGSL_SYNCSOURCE_PEEK_FAIL_DESTROY_LAYOUT  5U
#define DFM_KGSL_SYNCSOURCE_PEEK_FAIL_LAYOUT_MISMATCH 6U
#define DFM_KGSL_SYNCSOURCE_PEEK_FAIL_LAYOUT_OFFSETS  7U
#define DFM_KGSL_SYNCSOURCE_PEEK_FAIL_PROCESS_PRIV    8U
#define DFM_KGSL_SYNCSOURCE_PEEK_FAIL_LIVE_IDR        9U
#define DFM_KGSL_SYNCSOURCE_PEEK_FAIL_LOWEST_FREE     10U

#define DFM_KGSL_QUERY_ABI_VERSION 1U
#define DFM_KGSL_QUERY_VALIDATE_FD 1U
#define DFM_KGSL_QUERY_SYNCSOURCE_PEEK 2U
#define DFM_KGSL_QUERY_GPUOBJ_INFO 3U
#define DFM_KGSL_QUERY_MAX_EXCLUDED_IDS 4096U
#define DFM_KGSL_QUERY_BACKEND_FILE 1U
#define DFM_KGSL_QUERY_BACKEND_IDR_RCU 2U
#define DFM_KGSL_QUERY_BACKEND_NATIVE_INFO 3U

#define DFM_KGSL_QUERY_FAIL_TASK 101U
#define DFM_KGSL_QUERY_FAIL_ACCESS 102U
#define DFM_KGSL_QUERY_FAIL_FD 103U
#define DFM_KGSL_QUERY_FAIL_INFO_SYMBOL 104U
#define DFM_KGSL_QUERY_FAIL_INFO_RESULT 105U

struct dfm_kgsl_gpuobj_info {
    uint64_t gpuaddr;
    uint64_t flags;
    uint64_t size;
    uint64_t va_len;
    uint64_t va_addr;
    uint32_t id;
    uint32_t padding;
};

struct dfm_kgsl_query_req {
    uint32_t abi_version;
    uint32_t op;
    int32_t  pid;
    uint32_t target_fd;
    uint32_t min_id;
    uint32_t object_id;
    uint32_t excluded_count;
    uint32_t flags;
    uint64_t excluded_ids;
    uint32_t out_id;
    uint32_t out_backend;
    int32_t  out_errno;
    uint32_t out_fail_stage;
    struct dfm_kgsl_gpuobj_info out_info;
    uint64_t reserved[2];
};

struct dfm_hwb_info_req {
    uint32_t num_brps;
    uint32_t num_wrps;
    uint32_t max_points;
    uint32_t max_records;
};

struct dfm_hwb_slot_state {
    uint32_t flags;
    uint32_t type;
    uint64_t addr;
    uint64_t ctrl;
    uint64_t event_id;
};

struct dfm_hwb_perf_event_state {
    uint32_t flags;
    uint32_t type;
    uint32_t len;
    uint32_t slot;
    int      state;
    int      cpu;
    int      oncpu;
    uint32_t reserved;
    uint64_t addr;
    uint64_t hw_addr;
    uint64_t ctrl;
    uint64_t event_id;
};

struct dfm_hwb_slots_req {
    int      target_tid;
    int      task_cpu;
    int      observed_cpu;
    uint32_t flags;
    uint32_t num_brps;
    uint32_t num_wrps;
    uint32_t enabled_brp_mask;
    uint32_t enabled_wrp_mask;
    uint32_t occupied_brp_mask;
    uint32_t occupied_wrp_mask;
    uint32_t perf_event_count;
    uint32_t perf_event_total;
    uint32_t perf_brp_count;
    uint32_t perf_wrp_count;
    uint32_t active_perf_brp_count;
    uint32_t active_perf_wrp_count;
    uint32_t reserved[2];
    struct dfm_hwb_slot_state brps[DFM_HWB_MAX_HW_SLOTS];
    struct dfm_hwb_slot_state wrps[DFM_HWB_MAX_HW_SLOTS];
    struct dfm_hwb_perf_event_state perf_events[DFM_HWB_MAX_SLOT_EVENTS];
};

struct dfm_hwb_point_req {
    uint32_t type;
    uint32_t len;
    uint64_t addr;
};

struct dfm_hwb_set_req {
    int      target_tid;
    uint32_t point_count;
    uint32_t reserved;
    struct dfm_hwb_point_req points[DFM_HWB_MAX_POINTS];
};

struct dfm_hwb_record {
    uint32_t point_index;
    uint32_t type;
    uint64_t hit_count;
    uint64_t hit_addr;
    uint64_t fault_addr;
    uint64_t esr;
    uint64_t pc;
    uint64_t lr;
    uint64_t sp;
    uint64_t pstate;
    uint64_t x[31];
    uint32_t fpsr;
    uint32_t fpcr;
    uint64_t q[32][2];
};

struct dfm_hwb_point_snapshot {
    uint32_t type;
    uint32_t len;
    uint32_t record_count;
    uint32_t reserved;
    uint64_t addr;
    uint64_t overflow_count;
    struct dfm_hwb_record records[DFM_HWB_MAX_RECORDS];
};

struct dfm_hwb_snapshot {
    int      target_tid;
    uint32_t flags;
    uint32_t point_count;
    uint32_t reserved;
    uint64_t total_hits;
    struct dfm_hwb_point_snapshot points[DFM_HWB_MAX_POINTS];
};

struct dfm_hwb_read_req {
    uint64_t buf;
    uint64_t buf_size;
    uint64_t out_size;
};

struct dfm_file_io_req {
    char     path[DFM_FILE_PATH_MAX];
    uint64_t buf;
    uint64_t size;
    uint64_t offset;
    uint64_t out_size;
    uint64_t out_file_size;
    uint32_t flags;
    uint32_t reserved;
};

struct dfm_sf_groups_req {
    uint32_t abi_version;
    uint32_t reserved;
    uint32_t out_present;
    uint32_t out_added;
    uint32_t out_group_count;
    uint32_t out_reserved[3];
};

#define UDP_CAP_MAX_PAYLOAD 2048U
#define UDP_CAP_READ_MAX    32U
#define UDP_CAP_F_TRUNC     (1U << 0)

struct udp_cap_packet {
    uint64_t seq;
    uint64_t ts_ns;
    uint32_t src_ip;
    uint32_t dst_ip;
    uint16_t src_port;
    uint16_t dst_port;
    uint16_t payload_len;
    uint16_t flags;
    uint32_t sock_uid;
    uint32_t reserved;
    uint8_t  payload[UDP_CAP_MAX_PAYLOAD];
};

struct udp_cap_init_req {
    int      pid;
    uint32_t reserved0;
    uint16_t min_payload;
    uint16_t max_payload;
    uint32_t reserved1;
};

struct udp_cap_read_req {
    uint64_t buf;
    uint32_t max_count;
    uint32_t out_count;
    uint64_t overflow;
    uint64_t captured;
    uint32_t reserved;
};

struct touch_status {
    int installed;
    int patched_uid;
    char patched_path[64];
    char patched_comm[16];
    int abs_x_min, abs_x_max;
    int abs_y_min, abs_y_max;
    int has_mt_slot;
    int has_mt_tracking_id;
    int has_btn_touch;
    int last_reject_reason;
    unsigned int reject_uid_count;
    unsigned int reject_name_count;
    unsigned int reject_path_count;
    unsigned int reject_caps_count;
};

#endif

#define FATFISH_PUBLIC_TYPES_DEFINED 1
namespace FATFISH {
struct PacgaExecutionInfo {
    long ioctlResult = 0;
    bool kernelSupported = false;
};
struct SfGroupGrantInfo {
    long ioctlResult = 0;
    uint32_t present = 0;
    uint32_t added = 0;
    uint32_t groupCount = 0;
};
}

class FATFISHDriver {
public:
    using PacgaExecutionInfo = FATFISH::PacgaExecutionInfo;
    using SfGroupGrantInfo = FATFISH::SfGroupGrantInfo;
    bool IsConnected() const;
    bool Init();
    int GetFd();
    long Raw_Ioctl(unsigned long command, void* request = nullptr);
    void Exit();
    long Set_Logd_Read_Restricted(bool restricted);
    long Get_Logd_Read_Status(dfm_logd_read_status_req& out);
    int Get_PID(const char* name);
    bool Get_PIDs(const char* name, int* out_pids, size_t capacity, size_t& out_count, bool& truncated);
    bool Get_Module_Base(int pid, const char* name, uint64_t& base, uint64_t& size);
    bool Get_Module_Base2(int pid, const char* name, uint64_t max_vma_size, uint64_t& base, uint64_t& size);
    bool Get_Module_Path(int pid, const char* name, char* out, size_t out_size);
    bool Get_TLS(int pid, uint64_t& tls);
    int Get_Thread_Tid(int pid, const char* comm);
    bool Get_Thread_Tids(int pid, const char* comm, mem_thread_tid_info* out, size_t capacity, size_t& out_count, bool& truncated);
    bool Get_Thread_Stack(int tid, uint64_t& low, uint64_t& high, uint64_t* tls = nullptr);
    bool Execute_Pacga(int pid, uint64_t data, uint64_t modifier, uint64_t& out_result, PacgaExecutionInfo* info = nullptr);
    long Query_KGSL(dfm_kgsl_query_req& request);
    bool HWB_Info(dfm_hwb_info_req& out);
    bool HWB_Slots(int targetTid, dfm_hwb_slots_req& out);
    bool HWB_Set(int targetTid, const dfm_hwb_point_req* points, size_t pointCount);
    bool HWB_Read(dfm_hwb_snapshot& out);
    bool HWB_Clear();
    bool UDP_Init(int pid, uint16_t minPayload = 16, uint16_t maxPayload = UDP_CAP_MAX_PAYLOAD);
    bool UDP_Read(udp_cap_packet* out, uint32_t maxCount, uint32_t& outCount, uint64_t* overflow = nullptr, uint64_t* captured = nullptr);
    bool UDP_Stop();
    bool Acquire_Surfaceflinger_Groups(SfGroupGrantInfo* info = nullptr);
    bool Supports_Surfaceflinger_Groups();
    bool Read_Memory(int pid, uint64_t addr, void* buf, size_t size);
    bool Read_Memory_Cache(int pid, uint64_t addr, void* buf, size_t size);
    long Query_Mapping(int pid, uint64_t addr, mem_query_mapping_req& out);
    long Query_Access(int pid, uint64_t addr, mem_query_access_req& out);
    bool Supports_Process_Mem();
    long Open_Process_Mem(int pid, mem_open_process_mem_req& out);
    long Query_Process_Mem_Access(int fd, int pid, uint64_t addr, mem_query_access_req& out);
    long Arm_Process_Mem_Patch(int fd, uint64_t got, uint64_t original, uint64_t replacement, uint64_t delta);
    bool Touch_Init();
    bool Touch_Event(int slot, int x, int y, bool down);
    bool Touch_V2_Init();
    bool Touch_V2_Event(int slot, int x, int y, bool down);
    bool Touch_Get_Status(struct touch_status* out);
    long UDP_Bind_Fd(udp_cap_bind_req& request);
    long UDP_Read_V2(udp_cap_read_v2_req& request);

    template <typename T>
    T Read(int pid, uint64_t address) {
        T value{};
        Read_Memory(pid, address, &value, sizeof(T));
        return value;
    }
};

extern FATFISHDriver* const FATFISH_Driver;

#endif
