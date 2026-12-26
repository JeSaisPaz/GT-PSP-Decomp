/* Dense VFPU table probe: writes a concatenation of full-x2 segment sweeps
 * to host0:/gtvfpu/dense_all.bin in the fixed job order listed below. */
#include <pspkernel.h>
#include <pspthreadman.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

PSP_MODULE_INFO("gtvfpu_dense", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);

static uint32_t op_call(int op, uint32_t x) {
    uint32_t y = 0;
    switch (op) {
    case 0:
        asm volatile("mtv %1, S000.s\n\tvrcp.s S000.s, S000.s\n\tmfv %0, S000.s\n\t" : "=r"(y) : "r"(x) : "memory");
        break;
    case 1:
        asm volatile("mtv %1, S000.s\n\tvrsq.s S000.s, S000.s\n\tmfv %0, S000.s\n\t" : "=r"(y) : "r"(x) : "memory");
        break;
    case 2:
        asm volatile("mtv %1, S000.s\n\tvsin.s S000.s, S000.s\n\tmfv %0, S000.s\n\t" : "=r"(y) : "r"(x) : "memory");
        break;
    case 3:
        asm volatile("mtv %1, S000.s\n\tvcos.s S000.s, S000.s\n\tmfv %0, S000.s\n\t" : "=r"(y) : "r"(x) : "memory");
        break;
    case 4:
        asm volatile("mtv %1, S000.s\n\tvexp2.s S000.s, S000.s\n\tmfv %0, S000.s\n\t" : "=r"(y) : "r"(x) : "memory");
        break;
    case 5:
        asm volatile("mtv %1, S000.s\n\tvlog2.s S000.s, S000.s\n\tmfv %0, S000.s\n\t" : "=r"(y) : "r"(x) : "memory");
        break;
    case 6:
        asm volatile("mtv %1, S000.s\n\tvsqrt.s S000.s, S000.s\n\tmfv %0, S000.s\n\t" : "=r"(y) : "r"(x) : "memory");
        break;
    }
    return y;
}

struct Job { int op; int exp; int sign; uint32_t start; uint32_t stride; uint32_t count; };
static const struct Job jobs[] = {
    {2, 127, 0, 0x7f0000u, 1, 65536}, /* 1 sin seg0 dense (exact Q28 small) */
    {2, 127, 0, 0x3f0000u, 1, 65536}, /* 2 sin seg64 dense */
    {3, 127, 0, 0x000000u, 1, 65536}, /* 3 cos seg0 dense (magnitude sin seg0) */
    {5, 127, 0, 0x000000u, 1, 65536}, /* 4 log2 seg0 dense */
    {5, 127, 0, 0x400000u, 1, 65536}, /* 5 log2 seg64 dense */
    {0, 127, 0, 0x000000u, 1, 65536}, /* 6 rcp seg0 dense */
    {0, 127, 0, 0x400000u, 1, 65536}, /* 7 rcp seg64 dense */
    {6, 127, 0, 0x000000u, 2, 65536}, /* 8 sqrt even seg64 dense */
    {1, 127, 0, 0x000000u, 2, 65536}, /* 9 rsq even seg64 dense */
    {6, 128, 0, 0x000000u, 2, 65536}, /* 10 sqrt odd seg0 dense */
    {1, 128, 0, 0x000000u, 2, 65536}, /* 11 rsq odd seg0 dense */
    {4, 127, 0, 0x400000u, 1, 65536}, /* 12 exp2pos seg64 dense */
    {4, 127, 1, 0x7f0000u, 1, 65536}, /* 13 exp2neg seg0 dense */
};
#define NJOBS ((int)(sizeof(jobs)/sizeof(jobs[0])))

int main(void) {
    uint32_t *buf = (uint32_t *)malloc(65536 * 4u);
    if (!buf) return 4;
    FILE *f = fopen("host0:/gtvfpu/dense_all.bin", "wb");
    if (!f) { free(buf); return 5; }
    for (int j = 0; j < NJOBS; j++) {
        const struct Job *jb = &jobs[j];
        for (uint32_t i = 0; i < jb->count; i++) {
            uint32_t m = (jb->start + i * jb->stride) & 0x7fffffu;
            uint32_t in = ((uint32_t)jb->sign << 31) | ((uint32_t)jb->exp << 23) | m;
            buf[i] = op_call(jb->op, in);
        }
        fwrite(buf, 4u, jb->count, f);
    }
    fclose(f);
    free(buf);
    return 0;
}
