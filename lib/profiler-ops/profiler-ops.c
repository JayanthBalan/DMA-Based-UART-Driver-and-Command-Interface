
#include "profiler-ops.h"
#include <string.h>
#include "dma-uart2-sm-ops.h"
#include "serial-pc-ops.h"

#define FTAF_INIT_MSG "Timing Analysis Begin\n"
#define FTAF_DEINIT_MSG "Timing Analysis End\n"
#define FTAF_PROFILER_FULL_MSG "Profiler Full\n"

static ftaf_stats_t stats[FTAF_STAT_MAX_CNT] = {0};

static int8_t is_active_procs_stack[FTAF_STAT_MAX_CNT];
static int8_t is_active_procs_stack_top;

static int8_t current_proc_idx;
static uint8_t op_mode;

static void __attribute__((no_instrument_function)) ftaf_transfer_metrics_inst(ftaf_metrics_t *met);

static inline uint8_t __attribute__((no_instrument_function)) hash_modulo(uint32_t func_addr);
static int8_t __attribute__((no_instrument_function)) hashing_oa_lp(uint32_t func_addr);

static void __attribute__((no_instrument_function)) dwt_init(void);
static void __attribute__((no_instrument_function)) dwt_deinit(void);

static void __attribute__((no_instrument_function)) parent_child_relations_start(int8_t target);

static inline void __attribute__((no_instrument_function)) push_active_proc(int8_t id);
static inline int8_t __attribute__((no_instrument_function)) pop_active_proc(void);
static inline int8_t __attribute__((no_instrument_function)) peek_active_proc(void);

void __attribute__((no_instrument_function)) ftaf_init(uint8_t transfer_mode) {
    memset((void*)is_active_procs_stack, -1, FTAF_STAT_MAX_CNT*sizeof(int8_t));
    current_proc_idx = -1;
    is_active_procs_stack_top = -1;

    uart2_init(115200UL);
    dwt_init();

    op_mode = transfer_mode;

    dma_uart2_sm_transfer_norm_m2p((void*)FTAF_INIT_MSG, (sizeof(FTAF_INIT_MSG) - 1U));

    return;
}

void __attribute__((no_instrument_function)) ftaf_deinit(void) {
    memset((void*)is_active_procs_stack, -1, FTAF_STAT_MAX_CNT*sizeof(int8_t));
    current_proc_idx = -1;
    is_active_procs_stack_top = -1;

    dma_uart2_sm_transfer_norm_m2p((void*)FTAF_DEINIT_MSG, (sizeof(FTAF_DEINIT_MSG) - 1U));
    
    uart2_deinit();
    dwt_deinit();

    return;
}

void __attribute__((no_instrument_function)) ftaf_start(uint32_t func_addr) {
    int8_t idx = hashing_oa_lp(func_addr);
    if(idx == -1) {
        dma_uart2_sm_transfer_norm_m2p((void*)FTAF_PROFILER_FULL_MSG, (sizeof(FTAF_PROFILER_FULL_MSG) - 1U));
        uart2_wait_tx();
        exit(1);
    }

    stats[idx].metrics.func_addr = func_addr;
    stats[idx].metrics.calls++;

    parent_child_relations_start(idx);

    push_active_proc(idx);
    current_proc_idx = idx;

    stats[idx].start_cycle = DWT->CYCCNT;

    return;
}

void __attribute__((no_instrument_function)) ftaf_stop(void) {

}

static void __attribute__((no_instrument_function)) parent_child_relations_start(int8_t target) {
    if(is_active_procs_stack_top < 0) {
        stats[target].parent_proc_idx = -1;
        return;
    }
    
    int8_t parent = peek_active_proc();
    stats[target].parent_proc_idx = parent;

    stats[parent].child_proc_cnt++;

    return;
}

static inline void __attribute__((no_instrument_function)) push_active_proc(int8_t id) {
    is_active_procs_stack[++is_active_procs_stack_top] = id;

    return;
}

static inline int8_t __attribute__((no_instrument_function)) pop_active_proc(void) {
    return is_active_procs_stack[is_active_procs_stack_top--];
}

static inline int8_t __attribute__((no_instrument_function)) peek_active_proc(void) {
    return is_active_procs_stack[is_active_procs_stack_top];
}

static int8_t __attribute__((no_instrument_function)) hashing_oa_lp(uint32_t func_addr) {
    uint8_t hash_val = hash_modulo(func_addr);
    uint8_t iter;

    for(iter = hash_val; (stats[iter].metrics.func_addr != func_addr) && (stats[iter].metrics.func_addr != 0U); iter++) {
        if(hash_val >= FTAF_STAT_MAX_CNT) {
            iter = 0U;
        }
        else if(iter == hash_val) {
            return -1;
        }
    }

    return (int8_t)iter;
}

static inline uint8_t __attribute__((no_instrument_function)) hash_modulo(uint32_t func_addr) {
    return (uint8_t)(func_addr % FTAF_STAT_MAX_CNT);
}

static void __attribute__((no_instrument_function)) dwt_init(void) {
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;

    if((DWT->CTRL & DWT_CTRL_CYCCNTENA_Msk) != 0U) {
        return;
    }

    DWT->CYCCNT = 0U;

    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;

    return;
}

static void __attribute__((no_instrument_function)) dwt_deinit(void) {
    DWT->CTRL &= ~DWT_CTRL_CYCCNTENA_Msk;
    DWT->CYCCNT = 0U;

    return;
}

void __attribute__((no_instrument_function)) ftaf_transfer_all_metrics(void) {
    for(uint8_t iter = 0U; iter < FTAF_STAT_MAX_CNT; iter++) {
        ftaf_transfer_metrics_inst(&stats[iter].metrics);
    }

    return;
}

static void __attribute__((no_instrument_function)) ftaf_transfer_metrics_inst(ftaf_metrics_t *met) {
    dma_uart2_sm_transfer_norm_m2p((void *)met, sizeof(ftaf_metrics_t));

    return;
}

void __attribute__((no_instrument_function)) __cyg_profile_func_enter(void *this_fn, void *call_site) {
    uint32_t fn_addr = (((uint32_t)(uintptr_t)this_fn) & (~1U));
    ftaf_start(fn_addr);
}

void __attribute__((no_instrument_function)) __cyg_profile_func_exit(void *this_fn, void *call_site) {
    ftaf_stop();
}
