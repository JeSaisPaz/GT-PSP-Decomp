/* hwsem: generic Allegrex instruction probe for the real PSP.
 *
 * Reads a case file from host0:/gtvfpu/cases.txt, executes each case's word
 * program in a fixed register context and writes the full before/after state
 * back to host0:/gtvfpu/hw.txt.  The instruction words come from psp-as
 * (host side), so the hardware and every model execute identical bytes.
 *
 * Line format (cases.txt):  id:flag:nwords:gpr32csv:fpr32csv:hi:lo:fcsr:wordscsv
 *   flag  t = may trap: only run when selected by argv, one case per process
 * Line format (hw.txt):
 *   BEGIN <id>
 *   END <id>:<ogpr32csv>:<ofpr32csv>:<ohi>:<olo>:<ofcsr>:<dbuf512hex>
 *
 * Memory: dbuf is seeded byte i = (i*37+11) & 0xff; $s0 = dbuf, $s1 = dbuf+256.
 * Registers seeded/observed: v0,v1,a0-a3,t0-t9 (GPR), f0-f19, hi, lo, fcsr.
 * Every seeded register is observable; nothing else is compared.
 */
#include <pspkernel.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <psputils.h>

PSP_MODULE_INFO("gt_vfpu", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);

#define NW 96
struct P {
    unsigned gpr[32];   /*   0 */
    unsigned fpr[32];   /* 128 */
    unsigned hi;        /* 256 */
    unsigned lo;        /* 260 */
    unsigned fcsr;      /* 264 */
    unsigned dbuf;      /* 268 */
    unsigned ogpr[32];  /* 272 */
    unsigned ofpr[32];  /* 400 */
    unsigned ohi;       /* 528 */
    unsigned olo;       /* 532 */
    unsigned ofcsr;     /* 536 */
};

static unsigned code[NW] __attribute__((aligned(64)));
static unsigned char dbuf[512] __attribute__((aligned(64)));

static void run_probe(struct P *p, unsigned *cp)
{
    asm volatile(
        "addiu $sp,$sp,-24\n\t"
        "sw $ra,0($sp)\n\t"
        "sw $s0,4($sp)\n\t"
        "sw $s1,8($sp)\n\t"
        "lw $s0,268(%[p])\n\t"          /* dbuf */
        "addiu $s1,$s0,256\n\t"         /* dbuf+256 */
        "lw $t8,256(%[p])\n\t"          /* hi/lo/fcsr before the code */
        "mthi $t8\n\t"
        "lw $t8,260(%[p])\n\t"
        "mtlo $t8\n\t"
        "lw $t8,264(%[p])\n\t"
        "ctc1 $t8,$31\n\t"
        "lw $v0,8(%[p])\n\t"
        "lw $v1,12(%[p])\n\t"
        "lw $a0,16(%[p])\n\t"
        "lw $a1,20(%[p])\n\t"
        "lw $a2,24(%[p])\n\t"
        "lw $a3,28(%[p])\n\t"
        "lw $t0,32(%[p])\n\t"
        "lw $t1,36(%[p])\n\t"
        "lw $t2,40(%[p])\n\t"
        "lw $t3,44(%[p])\n\t"
        "lw $t4,48(%[p])\n\t"
        "lw $t5,52(%[p])\n\t"
        "lw $t6,56(%[p])\n\t"
        "lw $t7,60(%[p])\n\t"
        "lw $t8,96(%[p])\n\t"
        "lw $t9,100(%[p])\n\t"
        "lwc1 $f0,128(%[p])\n\t"
        "lwc1 $f1,132(%[p])\n\t"
        "lwc1 $f2,136(%[p])\n\t"
        "lwc1 $f3,140(%[p])\n\t"
        "lwc1 $f4,144(%[p])\n\t"
        "lwc1 $f5,148(%[p])\n\t"
        "lwc1 $f6,152(%[p])\n\t"
        "lwc1 $f7,156(%[p])\n\t"
        "lwc1 $f8,160(%[p])\n\t"
        "lwc1 $f9,164(%[p])\n\t"
        "lwc1 $f10,168(%[p])\n\t"
        "lwc1 $f11,172(%[p])\n\t"
        "lwc1 $f12,176(%[p])\n\t"
        "lwc1 $f13,180(%[p])\n\t"
        "lwc1 $f14,184(%[p])\n\t"
        "lwc1 $f15,188(%[p])\n\t"
        "lwc1 $f16,192(%[p])\n\t"
        "lwc1 $f17,196(%[p])\n\t"
        "lwc1 $f18,200(%[p])\n\t"
        "lwc1 $f19,204(%[p])\n\t"
        "jalr $ra,%[c]\n\t"
        "nop\n\t"
        "mfhi $t8\n\t"
        "sw $t8,528(%[p])\n\t"
        "mflo $t8\n\t"
        "sw $t8,532(%[p])\n\t"
        "cfc1 $t8,$31\n\t"
        "sw $t8,536(%[p])\n\t"
        "sw $v0,280(%[p])\n\t"
        "sw $v1,284(%[p])\n\t"
        "sw $a0,288(%[p])\n\t"
        "sw $a1,292(%[p])\n\t"
        "sw $a2,296(%[p])\n\t"
        "sw $a3,300(%[p])\n\t"
        "sw $t0,304(%[p])\n\t"
        "sw $t1,308(%[p])\n\t"
        "sw $t2,312(%[p])\n\t"
        "sw $t3,316(%[p])\n\t"
        "sw $t4,320(%[p])\n\t"
        "sw $t5,324(%[p])\n\t"
        "sw $t6,328(%[p])\n\t"
        "sw $t7,332(%[p])\n\t"
        "sw $t8,368(%[p])\n\t"
        "sw $t9,372(%[p])\n\t"
        "swc1 $f0,400(%[p])\n\t"
        "swc1 $f1,404(%[p])\n\t"
        "swc1 $f2,408(%[p])\n\t"
        "swc1 $f3,412(%[p])\n\t"
        "swc1 $f4,416(%[p])\n\t"
        "swc1 $f5,420(%[p])\n\t"
        "swc1 $f6,424(%[p])\n\t"
        "swc1 $f7,428(%[p])\n\t"
        "swc1 $f8,432(%[p])\n\t"
        "swc1 $f9,436(%[p])\n\t"
        "swc1 $f10,440(%[p])\n\t"
        "swc1 $f11,444(%[p])\n\t"
        "swc1 $f12,448(%[p])\n\t"
        "swc1 $f13,452(%[p])\n\t"
        "swc1 $f14,456(%[p])\n\t"
        "swc1 $f15,460(%[p])\n\t"
        "swc1 $f16,464(%[p])\n\t"
        "swc1 $f17,468(%[p])\n\t"
        "swc1 $f18,472(%[p])\n\t"
        "swc1 $f19,476(%[p])\n\t"
        "lw $s1,8($sp)\n\t"
        "lw $s0,4($sp)\n\t"
        "lw $ra,0($sp)\n\t"
        "addiu $sp,$sp,24\n\t"
        :
        : [p] "r"(p), [c] "r"(cp)
        : "memory", "v0", "v1", "a0", "a1", "a2", "a3",
          "t0", "t1", "t2", "t3", "t4", "t5", "t6", "t7", "t8", "t9",
          "hi", "lo", "$f0", "$f1", "$f2", "$f3", "$f4", "$f5", "$f6", "$f7",
          "$f8", "$f9", "$f10", "$f11", "$f12", "$f13", "$f14", "$f15",
          "$f16", "$f17", "$f18", "$f19", "$31");
}

static int parse_hex_list(const char *s, unsigned *out, int n)
{
    char buf[2048];
    strncpy(buf, s, sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = 0;
    char *save = 0, *t = strtok_r(buf, ",", &save);
    int i = 0;
    while (t && i < n) {
        out[i++] = (unsigned)strtoul(t, 0, 16);
        t = strtok_r(0, ",", &save);
    }
    return i;
}

static void emit_hex(FILE *f, const unsigned *v, int n)
{
    for (int i = 0; i < n; i++)
        fprintf(f, "%s%08x", i ? "," : "", v[i]);
}

static void emit_mem(FILE *f)
{
    for (int i = 0; i < 512; i++)
        fprintf(f, "%02x", dbuf[i]);
}

static void seed_mem(const char *hex)
{
    int n = (int)strlen(hex) / 2;
    for (int i = 0; i < 512; i++)
        dbuf[i] = (unsigned char)(i * 37 + 11);
    for (int i = 0; i < n && i < 512; i++) {
        char b[3] = { hex[2 * i], hex[2 * i + 1], 0 };
        dbuf[i] = (unsigned char)strtoul(b, 0, 16);
    }
}

static int run_case(const char *id, const char *gprs, const char *fprs,
                    unsigned hi, unsigned lo, unsigned fcsr,
                    const char *memhex, const char *wordstr, int nw, FILE *of)
{
    static struct P p;
    memset(&p, 0, sizeof(p));
    parse_hex_list(gprs, p.gpr, 32);
    parse_hex_list(fprs, p.fpr, 32);
    p.hi = hi;
    p.lo = lo;
    p.fcsr = fcsr;
    p.dbuf = (unsigned)(unsigned long)dbuf;

    unsigned words[NW];
    int n = parse_hex_list(wordstr, words, NW);
    if (n != nw) {
        fprintf(of, "BAD %s nwords %d != %d\n", id, n, nw);
        return -1;
    }
    if (n + 2 > NW) return -1;
    memcpy(code, words, (size_t)n * 4);
    code[n] = 0x03e00008;      /* jr $ra */
    code[n + 1] = 0;           /* nop */
    sceKernelDcacheWritebackInvalidateRange(code, (unsigned)(n + 2) * 4);
    sceKernelIcacheInvalidateRange(code, (unsigned)(n + 2) * 4);

    seed_mem(memhex);
    fprintf(of, "BEGIN %s\n", id);
    fflush(of);
    run_probe(&p, code);
    unsigned og[16] = {
        p.ogpr[2], p.ogpr[3], p.ogpr[4], p.ogpr[5], p.ogpr[6], p.ogpr[7],
        p.ogpr[8], p.ogpr[9], p.ogpr[10], p.ogpr[11], p.ogpr[12], p.ogpr[13],
        p.ogpr[14], p.ogpr[15], p.ogpr[24], p.ogpr[25],
    };
    fprintf(of, "END %s:", id);
    emit_hex(of, og, 16);
    fprintf(of, ":");
    emit_hex(of, p.ofpr, 20);
    fprintf(of, ":%08x:%08x:%08x:", p.ohi, p.olo, p.ofcsr);
    emit_mem(of);
    fprintf(of, "\n");
    fflush(of);
    return 0;
}

int main(int argc, char **argv)
{
    /* argv[1] = first case index to run (the host driver resumes here after a reset) */
    int start = argc > 1 ? atoi(argv[1]) : 0;
    FILE *cf = fopen("host0:/gtvfpu/cases.txt", "r");
    FILE *of = fopen("host0:/gtvfpu/hw.txt", start == 0 ? "w" : "a");
    if (!of) { of = fopen("host0:/gtvfpu/err.txt", "w"); if (of) fprintf(of, "no hw.txt\n"); if (of) fclose(of); return 1; }
    if (!cf) { fprintf(of, "no cases.txt\n"); fflush(of); fclose(of); return 1; }

    char line[8192];
    int idx = 0;
    while (fgets(line, sizeof(line), cf)) {
        line[strcspn(line, "\r\n")] = 0;
        if (!line[0] || line[0] == '#') continue;
        char *fields[10];
        int nf = 0;
        char *save = 0, *t = strtok_r(line, ":", &save);
        while (t && nf < 10) { fields[nf++] = t; t = strtok_r(0, ":", &save); }
        if (nf != 10) continue;
        if (idx++ < start) continue;
        run_case(fields[0], fields[3], fields[4],
                 (unsigned)strtoul(fields[5], 0, 16),
                 (unsigned)strtoul(fields[6], 0, 16),
                 (unsigned)strtoul(fields[7], 0, 16), fields[8], fields[9], atoi(fields[2]), of);
    }
    fprintf(of, "DONE %d\n", idx);
    fflush(of);
    fclose(of);
    fclose(cf);
    return 0;   /* never sceKernelExitGame(): under PSPLink it quits PSPLink */
}
