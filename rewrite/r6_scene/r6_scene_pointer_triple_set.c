/* GT PSP EBOOT 0x00309e84 - copy three words to +0x80 and point +0x8c at them. */
#include "r6_scene.h"

void r6_scene_pointer_triple_set(R6ScenePointerTriple *self, const R6SceneTripleSrc *src)
{
    if (src != 0) {
        self->field_80 = src->word[0];
        self->field_84 = src->word[1];
        self->field_88 = src->word[2];
    }
    GT_STORE_P(self->field_8c , src != 0 ? (const void *)&self->field_80 : (const void *)0);
}
