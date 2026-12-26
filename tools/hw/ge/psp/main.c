/* gehw: generic PSP GE list runner for hardware truth (GT Beyond, MIT).
 *
 * Reads host0:/gehw/cases.bin (built by tools/hw/ge/gehw.py), allocates the
 * fixed memory blocks it names, loads the global chunks once, then per case:
 * loads the case chunks, enqueues the case list, waits (continuing once after
 * a HANDLER_PAUSE when asked), and writes host0:/gehw/out/<name>.bin with the
 * callback events, sync observations, sceGeGetCmd registers and raw
 * framebuffer / depth-buffer bytes. Format: tools/hw/ge/gehw.py.
 */
#include <pspkernel.h>
#include <pspge.h>
#include <pspsysmem.h>
#include <psputils.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

PSP_MODULE_INFO("gt_gehw", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);
PSP_HEAP_SIZE_KB(4096);

#define MAXEV 64
static volatile int nev;
static volatile unsigned ev[MAXEV][4];

static void on_signal(int a0, void *a1, unsigned a2) {
    if (nev < MAXEV) { ev[nev][0] = 0; ev[nev][1] = a0; ev[nev][2] = (unsigned)a1; ev[nev][3] = a2; nev++; }
}
static void on_finish(int a0, void *a1, unsigned a2) {
    if (nev < MAXEV) { ev[nev][0] = 1; ev[nev][1] = a0; ev[nev][2] = (unsigned)a1; ev[nev][3] = a2; nev++; }
}

static unsigned *data;
static unsigned pos, words;
static unsigned rd(void) { return pos < words ? data[pos++] : 0; }

static FILE *logf;
#define LOG(...) do { if (logf) { fprintf(logf, __VA_ARGS__); fflush(logf); } } while (0)

static unsigned char *ptr_for(unsigned addr) {
    addr &= 0x1FFFFFFF;
    if (addr >= 0x04000000 && addr < 0x04800000) return (unsigned char *)(0x44000000 | (addr & 0x7FFFFF));  /* keep the mirror */
    return (unsigned char *)(addr | 0x40000000);  /* uncached RAM: no writeback needed */
}

static void load_chunks(unsigned n) {
    for (unsigned i = 0; i < n; ++i) {
        unsigned addr = rd(), len = rd();
        memcpy(ptr_for(addr), &data[pos], len);
        pos += (len + 3) / 4;
    }
}

int main(int argc, char **argv) {
    logf = fopen("host0:/gehw/log.txt", "w");
    FILE *f = fopen("host0:/gehw/cases.bin", "rb");
    if (!f) { LOG("no cases.bin\n"); return 1; }
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    data = malloc(size + 4);
    if (!data) { LOG("malloc %ld failed\n", size); return 1; }
    fread(data, 1, size, f);
    fclose(f);
    words = size / 4;
    if (rd() != 0x57484547) { LOG("bad magic\n"); return 1; }   /* 'GEHW' */
    rd();  /* version */
    unsigned nblocks = rd();
    for (unsigned i = 0; i < nblocks; ++i) {
        unsigned addr = rd(), sz = rd();
        SceUID uid = sceKernelAllocPartitionMemory(2, "gehw", PSP_SMEM_Addr, sz, (void *)addr);
        void *got = uid >= 0 ? sceKernelGetBlockHeadAddr(uid) : 0;
        LOG("block %08x size %x -> uid %08x at %p\n", addr, sz, uid, got);
        if (uid < 0 || (unsigned)got != addr) { LOG("BLOCK FAILED\n"); return 1; }
    }
    load_chunks(rd());

    PspGeCallbackData cb;
    memset(&cb, 0, sizeof(cb));
    cb.signal_func = (PspGeCallback)on_signal;
    cb.signal_arg = (void *)0x5157;
    cb.finish_func = (PspGeCallback)on_finish;
    cb.finish_arg = (void *)0xF151;
    int cbid = sceGeSetCallback(&cb);
    LOG("cbid %d\n", cbid);

    unsigned ncases = rd();
    for (unsigned c = 0; c < ncases; ++c) {
        char name[33];
        memcpy(name, &data[pos], 32); name[32] = 0; pos += 8;
        unsigned flags = rd(), list = rd();
        unsigned fb = rd(), fbstride = rd(), fbbpp = rd(), fbw = rd(), fbh = rd();
        unsigned zb = rd(), zstride = rd();
        unsigned nregs = rd();
        unsigned regs[64];
        for (unsigned i = 0; i < nregs; ++i) { unsigned r = rd(); if (i < 64) regs[i] = r; }
        if (nregs > 64) nregs = 64;
        load_chunks(rd());
        sceKernelDcacheWritebackInvalidateAll();

        unsigned sync[32][2]; unsigned nsync = 0;
        nev = 0;
        unsigned status = 0;
        int id = sceGeListEnQueue((void *)list, NULL, cbid, NULL);
        if (id < 0) status = 2;
        int continued = 0;
        unsigned t;
        for (t = 0; status == 0 && t < 2000; ++t) {
            int s = sceGeListSync(id, 1);
            if (s <= 0) { if (nsync < 32) { sync[nsync][0] = 1; sync[nsync][1] = s; nsync++; } break; }
            if (s == 4 && (flags & 1) && !continued) {
                sceKernelDelayThread(2000);
                if (nsync < 28) {
                    sync[nsync][0] = 2; sync[nsync][1] = sceGeListSync(id, 1); nsync++;
                    sync[nsync][0] = 3; sync[nsync][1] = sceGeDrawSync(1); nsync++;
                    sync[nsync][0] = 4; sync[nsync][1] = nev; nsync++;
                    for (unsigned i = 0; i < nregs && nsync < 32; ++i) { sync[nsync][0] = 0x100 + regs[i]; sync[nsync][1] = sceGeGetCmd(regs[i]); nsync++; }
                }
                int r = sceGeContinue();
                if (nsync < 32) { sync[nsync][0] = 5; sync[nsync][1] = r; nsync++; }
                continued = 1;
            }
            sceKernelDelayThread(1000);
        }
        if (status == 0 && t >= 2000) {
            status = 1;
            sceGeBreak(1, NULL);
        }
        sceGeDrawSync(0);

        char path[96];
        sprintf(path, "host0:/gehw/out/%s.bin", name);
        FILE *o = fopen(path, "wb");
        if (!o) { LOG("cannot write %s\n", path); continue; }
        unsigned hdr[4] = {0x53524547, status, (unsigned)id, nev};   /* 'GERS' */
        fwrite(hdr, 4, 4, o);
        for (int i = 0; i < nev && i < MAXEV; ++i) fwrite((void *)ev[i], 4, 4, o);
        fwrite(&nsync, 4, 1, o);
        fwrite(sync, 8, nsync, o);
        fwrite(&nregs, 4, 1, o);
        for (unsigned i = 0; i < nregs; ++i) { unsigned v[2] = {regs[i], sceGeGetCmd(regs[i])}; fwrite(v, 4, 2, o); }
        unsigned fbbytes = (fbw && !(flags & 2)) ? fbbpp * fbw : 0;
        unsigned dims[3] = {fbbytes, fbh, zb ? 2 * fbw : 0};
        fwrite(dims, 4, 3, o);
        for (unsigned y = 0; y < fbh && fbbytes; ++y) fwrite(ptr_for(fb + y * fbstride * fbbpp), 1, fbbytes, o);
        for (unsigned y = 0; y < fbh && zb; ++y) fwrite(ptr_for(zb + y * zstride * 2), 1, 2 * fbw, o);
        fclose(o);
        LOG("case %s status %u id %08x events %d\n", name, status, id, nev);
    }
    LOG("DONE %u\n", ncases);
    if (logf) fclose(logf);
    return 0;   /* never sceKernelExitGame under PSPLink */
}
