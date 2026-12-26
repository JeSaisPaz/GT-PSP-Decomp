/* GT PSP EBOOT 0x003077dc - invoke the callback with each byte-swapped word while the byte-swapped count is positive. */
#include "r6_scene.h"

void r6_scene_be_list_call_b(R6SceneBEList *self, void (*callback)(u32 value))
{
    s32 count;
    s32 i;

    if (callback == 0)
        return;
    count = (s32)(((self->count_be) << 24) | (((self->count_be) >> 8) & 0xffu) << 16 | (((self->count_be) >> 16) & 0xffu) << 8 | ((self->count_be) >> 24));
    for (i = 0; i < count; i++) {
        u32 value = (((self->item[i].word_be) << 24) | (((self->item[i].word_be) >> 8) & 0xffu) << 16 | (((self->item[i].word_be) >> 16) & 0xffu) << 8 | ((self->item[i].word_be) >> 24));
        callback(value);
    }
}
