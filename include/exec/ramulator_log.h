#ifndef RAMULATOR_LOG_H
#define RAMULATOR_LOG_H

#include <stdint.h>

#define RAMULATOR_OP_LOAD    0
#define RAMULATOR_OP_STORE   1
#define RAMULATOR_OP_DC_ZVA  2

#define RAMULATOR_SHM_NAME "/ramulator_qemu_shm"
#define RC_BATCH_SIZE (128 * sizeof(LogRecord))
#define LOG_BUFFER_SIZE_PER_CPU (341 * RC_BATCH_SIZE)
#define TTBR0_BADDR_MASK 0x0000FFFFFFFFFFFFULL

extern bool ramulator_trace_active;
extern uint64_t ramulator_target_ttbr0;

typedef struct TCGv_i64_d *TCGv_i64;

void ramulator_request(bool start, uint64_t ttbr0);
void ramulator_init_shm_for_cpu(int cpu_index, void *cpu_state_ptr);
void gen_ramulator_count_instruction(void);
void gen_ramulator_ptr_increment(int op, int size, TCGv_i64 vaddr, unsigned oi);
void ramulator_reset_counters(void);
void ramulator_write_metadata(void);

#endif