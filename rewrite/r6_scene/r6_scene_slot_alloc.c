/* GT PSP EBOOT 0x003232d4 - allocate the next slot for a value tag. */
#include "r6_scene.h"

void r6_scene_slot_alloc(R6SceneSlotPool *self, u32 value)
{
    u32 tag = value & 0xffu;
    s16 *heads = GT_LOAD_P(s16, self->heads);
    R6SceneValueSlot *slots = GT_LOAD_P(R6SceneValueSlot, self->slots);
    u8 *tags = GT_LOAD_P(u8, self->tags);
    u16 pending = self->field_1e;
    u16 next = (u16)((self->field_1c + 1u) & 0x7fffu);
    s16 old;
    self->field_1c = next;
    if (pending != 0) {
        self->field_1e = pending - 1;
    } else if (slots[next].field_02 < 0) {
        heads[tags[next]] = -1;
    } else {
        slots[slots[next].field_02].field_00 = -1;
    }
    old = heads[tag];
    if (old >= 0)
        GT_LOAD_P(R6SceneValueSlot, self->slots)[old].field_02 = (s16)next;
    slots[next].field_02 = -1;
    slots[next].field_00 = old;
    tags[next] = (u8)tag;
    heads[tag] = (s16)next;
}
