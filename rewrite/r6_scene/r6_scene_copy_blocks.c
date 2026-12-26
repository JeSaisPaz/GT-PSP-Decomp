/* GT PSP EBOOT 0x003048f0 - copy twelve 16-byte blocks from src to the object +0xe4 area. */
#include "r6_scene.h"

void r6_scene_copy_blocks(R6SceneCopyObj *self, const R6SceneCopyBlock *src)
{
    u32 i;

    for (i = 0; i < 12; i++) {
        u32 w0 = src[i].word_00;
        u32 w1 = src[i].word_04;
        u32 w2 = src[i].word_08;
        u32 w3 = src[i].word_0c;
        self->block[i].word_00 = w0;
        self->block[i].word_04 = w1;
        self->block[i].word_08 = w2;
        self->block[i].word_0c = w3;
    }
}
