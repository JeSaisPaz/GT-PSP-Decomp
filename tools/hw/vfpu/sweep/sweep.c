/* VFPU transcendental sweep probe: runs one VFPU op over a contiguous
 * exponent/mantissa range and streams the 32-bit results to host0:/gtvfpu/.
 * Inputs are uint32 float patterns; args:
 *   sweep.prx <op> <exp> <sign> <start> <stride> <count> <outfile>
 * op: rcp rsq sin cos exp2 log2 sqrt.  mantissa = (start+i*stride) & 0x7fffff.
 * Writes in 64K-word chunks so the full 2^23-mantissa sweep fits in RAM.
 */
#include <pspkernel.h>
#include <pspthreadman.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

PSP_MODULE_INFO("gtvfpu_sweep", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);

#define CHUNK 65536u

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

static int op_id(const char *s) {
    static const char *names[] = {"rcp", "rsq", "sin", "cos", "exp2", "log2", "sqrt"};
    for (int i = 0; i < 7; i++) if (!strcmp(s, names[i])) return i;
    return -1;
}

int main(int argc, char **argv) {
    if (argc < 8) return 2;
    int op = op_id(argv[1]);
    int exp = (int)strtol(argv[2], 0, 0) & 0xff;
    int sign = atoi(argv[3]) & 1;
    uint32_t start = (uint32_t)strtol(argv[4], 0, 0);
    uint32_t stride = (uint32_t)strtol(argv[5], 0, 0);
    uint32_t count = (uint32_t)strtol(argv[6], 0, 0);
    char path[256];
    snprintf(path, sizeof(path), "host0:/gtvfpu/%s", argv[7]);
    if (op < 0) return 3;
    uint32_t *buf = (uint32_t *)malloc(CHUNK * 4u);
    if (!buf) return 4;
    FILE *f = fopen(path, "wb");
    if (!f) { free(buf); return 5; }
    for (uint32_t base = 0; base < count; ) {
        uint32_t n = count - base;
        if (n > CHUNK) n = CHUNK;
        for (uint32_t i = 0; i < n; i++) {
            uint32_t m = (start + (base + i) * stride) & 0x7fffffu;
            uint32_t in = ((uint32_t)sign << 31) | ((uint32_t)exp << 23) | m;
            buf[i] = op_call(op, in);
        }
        fwrite(buf, 4u, n, f);
        base += n;
    }
    fclose(f);
    free(buf);
    return 0;
}
