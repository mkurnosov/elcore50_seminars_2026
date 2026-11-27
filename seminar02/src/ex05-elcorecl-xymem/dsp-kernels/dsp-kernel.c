#include <stdio.h>
#include <stdint.h>

void test_kernel(uint32_t addr0, uint32_t addr1, uint32_t addr2, uint32_t *out)
{
    printf("core id: %d\n", get_core_id());
    printf("kernel arg0:      0x%08x\n", addr0);
    printf("kernel arg1:      0x%08x\n", addr1);
    printf("kernel arg2:      0x%08x\n", addr2);
    printf("kernel out:       0x%08x\n", out);

    printf("kernel malloc(1): %p\n", malloc(1));
    printf("kernel sbrk:      %p\n", sbrk(0));

    out[0] = addr0;
    out[1] = addr1;
    out[2] = addr2;
}

