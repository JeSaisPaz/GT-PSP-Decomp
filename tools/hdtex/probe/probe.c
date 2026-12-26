// Draws each record of probe.bin once, so that PPSSPP with "save new textures" names it. A record's texture data
// sits at base + its offset (base.txt), and PPSSPP puts that address into the name: that says which file is whose.
// probe.bin: count, then per record nine words (texture format, swizzle, CLUT format word, CLUT blocks, log2 width,
// log2 height, buffer width, CLUT offset, data offset), then the CLUTs and data. Own code; made by make.py.
#include <pspdisplay.h>
#include <pspgu.h>
#include <pspkernel.h>
#include <stdio.h>

PSP_MODULE_INFO("hdprobe", 0, 1, 0);
PSP_HEAP_SIZE_KB(1024);

static unsigned char file[17 << 20] __attribute__((aligned(16)));
static unsigned int list[65536] __attribute__((aligned(16)));

int main(void) {
    FILE* f = fopen("disc0:/PSP_GAME/USRDIR/probe.bin", "rb");
    if (!f || fread(file, 1, sizeof file, f) < 4) sceKernelExitGame();
    fclose(f);
    f = fopen("ms0:/base.txt", "w");
    fprintf(f, "%08x\n", (unsigned)file);
    fclose(f);
    sceKernelDcacheWritebackInvalidateAll();

    sceGuInit();
    sceGuStart(GU_DIRECT, list);
    sceGuDrawBuffer(GU_PSM_8888, (void*)0, 512);
    sceGuDispBuffer(480, 272, (void*)0x88000, 512);
    sceGuScissor(0, 0, 480, 272);
    sceGuEnable(GU_SCISSOR_TEST);
    sceGuEnable(GU_TEXTURE_2D);
    sceGuTexFunc(GU_TFX_REPLACE, GU_TCC_RGBA);
    sceGuTexFilter(GU_NEAREST, GU_NEAREST);
    sceGuFinish();
    sceGuSync(0, 0);
    sceGuDisplay(GU_TRUE);

    const unsigned count = *(const unsigned*)file;
    const unsigned* r = (const unsigned*)(file + 4);
    for (unsigned i = 0; i < count;) {
        sceGuStart(GU_DIRECT, list);
        for (unsigned at = 0; at < 64 && i < count; ++at, ++i, r += 9) {
            const unsigned w = 1u << r[4], h = 1u << r[5];
            if (r[3]) {
                sceGuClutMode(r[2] & 3, (r[2] >> 2) & 31, (r[2] >> 8) & 255, (r[2] >> 16) & 31);
                sceGuClutLoad(r[3], file + r[7]);
            }
            sceGuTexMode(r[0], 0, 0, r[1]);
            sceGuTexImage(0, w, h, r[6], file + r[8]);
            sceGuTexFlush();
            short* v = (short*)sceGuGetMemory(10 * sizeof(short));
            const short x = (at % 8) * 32, y = (at / 8) * 32;
            v[0] = 0, v[1] = 0, v[2] = x, v[3] = y, v[4] = 0;
            v[5] = w, v[6] = h, v[7] = x + 32, v[8] = y + 32, v[9] = 0;
            sceGuDrawArray(GU_SPRITES, GU_TEXTURE_16BIT | GU_VERTEX_16BIT | GU_TRANSFORM_2D, 2, 0, v);
        }
        sceGuFinish();
        sceGuSync(0, 0);
        sceDisplayWaitVblankStart();
        sceGuSwapBuffers();
    }
    for (int i = 0; i < 120; ++i) sceDisplayWaitVblankStart();  // PPSSPP writes its files off the draw
    f = fopen("ms0:/done", "w");
    if (f) fclose(f);
    sceKernelExitGame();
    return 0;
}
