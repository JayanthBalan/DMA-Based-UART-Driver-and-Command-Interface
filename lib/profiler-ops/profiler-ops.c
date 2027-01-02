
#include "profiler-ops.h"
#include <string.h>
#include "dma-uart2-sm-ops.h"
#include "serial-pc-ops.h"

#define FTAF_INIT_MSG "Timing Analysis Begin\n"

static ftaf_stats_t stats[FTAF_STAT_MAX_CNT] = {0};
static uint8_t stats_cnt = 0U;

int8_t is_active_procs[FTAF_STAT_MAX_CNT];
int8_t current_proc_idx;

uint8_t op_mode;

static void __attribute__((no_instrument_function)) ftaf_transfer_metrics_inst(ftaf_metrics_t *met);

void __attribute__((no_instrument_function)) ftaf_init(uint8_t transfer_mode) {
    memset((void*)is_active_procs, -1, FTAF_STAT_MAX_CNT*sizeof(int8_t));
    current_proc_idx = -1;
    uart2_init(115200UL);
    dma_uart2_sm_transfer_norm_m2p((void*)FTAF_INIT_MSG, 22U);

    op_mode = transfer_mode;

    return;
}

void __attribute__((no_instrument_function)) ftaf_deinit(void) {
    memset((void*)is_active_procs, -1, FTAF_STAT_MAX_CNT*sizeof(int8_t));
    current_proc_idx = -1;
    uart2_deinit();

    return;
}

void __attribute__((no_instrument_function)) ftaf_start(const char *proc_name, uint8_t idx) {

}

void __attribute__((no_instrument_function)) ftaf_stop(uint8_t idx, uint8_t met) {

}

void __attribute__((no_instrument_function)) ftaf_transfer_all_metrics(void) {
    for(uint8_t iter = 0U; iter < stats_cnt; iter++) {
        ftaf_transfer_metrics_inst(&stats[iter].metrics);
    }

    return;
}

static void __attribute__((no_instrument_function)) ftaf_transfer_metrics_inst(ftaf_metrics_t *met) {
    dma_uart2_sm_transfer_norm_m2p((void *)met, sizeof(ftaf_metrics_t));

    return;
}

void __attribute__((no_instrument_function)) __cyg_profile_func_enter(void *this_fn, void *call_site) {
    ftaf_start(STRINGIFY(this_fn));
}

void __attribute__((no_instrument_function)) __cyg_profile_func_exit(void *this_fn, void *call_site) {
    ftaf_stop();
}
