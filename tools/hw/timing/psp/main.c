/* gt_timing: PSP hardware timing measurement (GT Beyond, MIT).
 *
 * Records: vblank period via sceDisplayWaitVblankStart +
 * sceKernelGetSystemTimeWide, sceRtcGetCurrentTick relation, sceRtcGetTickResolution,
 * sceDisplayGetVcount tracking, and tight-loop API tick granularity.
 * Writes host0:/timing/timing.bin and host0:/timing/log.txt (format: manifest.json
 * written by tools/hw/timing/run.py).
 */
#include <pspkernel.h>
#include <pspdisplay.h>
#include <psprtc.h>
#include <pspthreadman.h>
#include <stdio.h>
#include <string.h>

PSP_MODULE_INFO("gt_timing", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);
PSP_HEAP_SIZE_KB(256);

#define NVB 2048
#define NVREL 512
#define TIGHT_ITERS 10000

static unsigned long long vb_t[NVB];
static unsigned long long vb_rtc[NVB];
static unsigned int vb_vc[NVB];
static unsigned long long rel_t[NVREL];
static unsigned long long rel_rtc[NVREL];
static unsigned int rel_vc[NVREL];

static void put_u32(FILE* f, unsigned int v) { fwrite(&v, 4, 1, f); }
static void put_u64(FILE* f, unsigned long long v) { fwrite(&v, 8, 1, f); }

int main(int argc, char** argv) {
    FILE* log = fopen("host0:/timing/log.txt", "w");
    if (log) { fprintf(log, "start\n"); fflush(log); }
    FILE* out = fopen("host0:/timing/timing.bin", "wb");
    if (!out) {
        if (log) { fprintf(log, "cannot open timing.bin\n"); fclose(log); }
        return 1;
    }
    unsigned int tick_res = (unsigned int)sceRtcGetTickResolution();
    unsigned int pre_vc = (unsigned int)sceDisplayGetVcount();
    unsigned int first_vc = 0, wait_errs = 0;

    for (int i = 0; i < NVB; ++i) {
        int r = sceDisplayWaitVblankStart();
        if (r < 0) ++wait_errs;
        unsigned long long t = (unsigned long long)sceKernelGetSystemTimeWide();
        unsigned long long rt = 0;
        sceRtcGetCurrentTick(&rt);
        unsigned int vc = (unsigned int)sceDisplayGetVcount();
        if (i == 0) first_vc = vc;
        vb_t[i] = t;
        vb_rtc[i] = rt;
        vb_vc[i] = vc;
        if (log && (i % 256 == 0 || i == NVB - 1)) {
            fprintf(log, "vb %d t %llu rtc %llu vc %u\n", i, t, rt, vc);
            fflush(log);
        }
    }
    unsigned int post_vc = (unsigned int)sceDisplayGetVcount();

    for (int i = 0; i < NVREL; ++i) {
        unsigned long long t0 = (unsigned long long)sceKernelGetSystemTimeWide();
        unsigned long long rt = 0;
        sceRtcGetCurrentTick(&rt);
        unsigned int vc = (unsigned int)sceDisplayGetVcount();
        rel_t[i] = t0;
        rel_rtc[i] = rt;
        rel_vc[i] = vc;
        sceKernelDelayThread(1000);
    }

    unsigned long long prev_s = (unsigned long long)sceKernelGetSystemTimeWide();
    unsigned long long prev_r = 0;
    sceRtcGetCurrentTick(&prev_r);
    unsigned long long min_ds = ~0ULL, min_dr = ~0ULL;
    unsigned int chg_s = 0, chg_r = 0;
    for (unsigned int i = 0; i < TIGHT_ITERS; ++i) {
        unsigned long long s = (unsigned long long)sceKernelGetSystemTimeWide();
        unsigned long long r = 0;
        sceRtcGetCurrentTick(&r);
        if (s != prev_s) {
            unsigned long long d = s - prev_s;
            if (d < min_ds) min_ds = d;
            ++chg_s;
            prev_s = s;
        }
        if (r != prev_r) {
            unsigned long long d = r - prev_r;
            if (d < min_dr) min_dr = d;
            ++chg_r;
            prev_r = r;
        }
    }

    put_u32(out, 0x314D4954u);  /* "TIM1" */
    put_u32(out, 1u);
    put_u32(out, NVB);
    put_u32(out, NVREL);
    put_u32(out, tick_res);
    put_u32(out, wait_errs);
    put_u32(out, pre_vc);
    put_u32(out, first_vc);
    put_u32(out, post_vc);
    put_u32(out, TIGHT_ITERS);
    for (int i = 0; i < NVB; ++i) put_u64(out, vb_t[i]);
    for (int i = 0; i < NVB; ++i) put_u64(out, vb_rtc[i]);
    for (int i = 0; i < NVB; ++i) { unsigned int v = vb_vc[i]; fwrite(&v, 4, 1, out); }
    for (int i = 0; i < NVREL; ++i) put_u64(out, rel_t[i]);
    for (int i = 0; i < NVREL; ++i) put_u64(out, rel_rtc[i]);
    for (int i = 0; i < NVREL; ++i) { unsigned int v = rel_vc[i]; fwrite(&v, 4, 1, out); }
    put_u64(out, min_ds);
    put_u64(out, min_dr);
    put_u32(out, chg_s);
    put_u32(out, chg_r);
    fclose(out);
    if (log) {
        fprintf(log, "DONE tick_res %u pre_vc %u first_vc %u post_vc %u wait_errs %u min_ds %llu min_dr %llu chg_s %u chg_r %u\n",
                tick_res, pre_vc, first_vc, post_vc, wait_errs, min_ds, min_dr, chg_s, chg_r);
        fclose(log);
    }
    return 0;
}
