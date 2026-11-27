#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#include <elcore-runtime.h>
#include <elcore50-dsplib/asm_func.h>
#include <elcore50-dsplib/elcore50.h>
#include <elcore50-dsplib/reference.h>

#define count_tics(tic_addr, instr_addr)        \
  asm volatile(                                 \
      "tcr     tic_cntr, r18  trl    %0, r6\n \
        tcr     instr_cntr, r19 trl    %1, r7\n \
        stl     r18, (r6)    stl     r19, (r7)" \
      :                                         \
      : "r"(tic_addr), "r"(instr_addr))

enum {
    XYRAM_ELEMS_MAX = (512 * 1024) / sizeof(uint32_t)
};

volatile float xyram_data[XYRAM_ELEMS_MAX] __attribute__((section(".xyram")));
volatile float ddr_data[XYRAM_ELEMS_MAX];

uint64_t get_ticks()
{
    uint64_t ticks;
    asm volatile("tcd tic_cntr, %0" : "=r"(ticks) : :);
    return ticks;
}

void init_vec(float *vec, int size)
{
    for (int i = 0; i < size; ++i) {
        vec[i] = (rand() % 100) * 0.01 + rand() % 20 - 10;
    }
}

void test_xyram()
{
    int size = 512;
    uint32_t tic_count[2], instruction_count[2];

    disable_l2_cache();
    float *src0 = (float *)xyram_data;
    float *src1 = src0 + size;
    float *dst = src1 + size;

    init_vec(src0, size);
    init_vec(src1, size);
    for (int i = 0; i < 5; ++i) {
        count_tics(tic_count, instruction_count);
        add_fl(src0, src1, dst, size);
        count_tics(&tic_count[1], &instruction_count[1]);
        printf("XYRAM %d: tics=%10u, inst=%10u\n", i, tic_count[1] - tic_count[0], instruction_count[1] - instruction_count[0]);
    }
}

void test_ddr()
{
    int size = 512;
    uint32_t tic_count[2], instruction_count[2];

    disable_l2_cache();
    float *src0 = (float *)ddr_data;
    float *src1 = src0 + size;
    float *dst = src1 + size;

    init_vec(src0, size);
    init_vec(src1, size);
    for (int i = 0; i < 5; ++i) {
        count_tics(tic_count, instruction_count);
        add_fl(src0, src1, dst, size);
        count_tics(&tic_count[1], &instruction_count[1]);
        printf("DDR %d: tics=%10u, inst=%10u\n", i, tic_count[1] - tic_count[0], instruction_count[1] - instruction_count[0]);
    }
}

int main(int argc, char* argv[])
{
    test_xyram();
    test_ddr();

    return 0;
}
