
#include "profiler-ops.h"

static ftaf_stats_t stats[FTAF_STAT_MAX_CNT] = {0};
static uint8_t stats_cnt = 0U;

static void ftaf_transfer_metrics_inst(ftaf_metrics_t *met);

void ftaf_transfer_all_metrics(void) {
    for(uint8_t iter = 0U; iter < stats_cnt; iter++) {
        ftaf_transfer_metrics_inst(&stats[iter].metrics);
    }

    return;
}

static void ftaf_transfer_metrics_inst(ftaf_metrics_t *met) {
    dma_uart2_sm_transfer_norm_m2p((void *)met, sizeof(ftaf_metrics_t));

    return;
}
