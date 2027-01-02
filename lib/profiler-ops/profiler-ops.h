
#ifndef PROFILER_OPS_H
#define PROFILER_OPS_H

#include <stdint.h>
#include "stm32f4xx.h"

#define DEFAULT_FTAF_STAT_MAX_CNT 128U
#ifndef FTAF_STAT_MAX_CNT
#define FTAF_STAT_MAX_CNT DEFAULT_FTAF_STAT_MAX_CNT
#endif

#define FTAF_TRANSFER_METRICS 1U
#define FTAF_NO_TRANSFER_METRICS 0U

#define STRINGIFY(name) #name

typedef struct _ftaf_metrics {
    uint64_t iet_total_cycles;
    uint64_t xet_total_cycles;

    uint32_t iet_min_cycles;
    uint32_t iet_max_cycles;
    uint32_t iet_avg_cycles;

    uint32_t xet_min_cycles;
    uint32_t xet_max_cycles;
    uint32_t xet_avg_cycles;

    uint32_t iet_curr_cycles;
    uint32_t xet_curr_cycles;

    uint32_t calls;

    const char *name;
} ftaf_metrics_t;

typedef struct _ftaf_stats {
    ftaf_metrics_t metrics;

    uint32_t start_cycle;

    uint32_t child_proc_cycles;
    uint8_t child_proc_cnt;
    uint8_t parent_proc_idx;
} ftaf_stats_t;

void __attribute__((no_instrument_function)) ftaf_start(const char *proc_name);
void __attribute__((no_instrument_function)) ftaf_stop(void);
void __attribute__((no_instrument_function)) ftaf_transfer_all_metrics(void);
void __attribute__((no_instrument_function)) ftaf_init(uint8_t transfer_mode);
void __attribute__((no_instrument_function)) ftaf_deinit(void);

#endif
