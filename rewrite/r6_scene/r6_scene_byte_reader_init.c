/* GT PSP EBOOT 0x00322b28 - initialise a byte-stream reader from an address and length. */
#include "r6_scene.h"

void r6_scene_byte_reader_init(R6SceneByteReader *self, const u8 *data, s32 length)
{
    u32 misalign = gt_ptr_misalign(data, 2);
    const u8 *aligned = data - misalign;
    const u16 *cursor = (const u16 *)(const void *)aligned;
    const u8 *end = data + length;

    self->field_04 = (u32)*cursor >> (misalign * 8u);
    self->field_20 = (s16)((s32)misalign * -8);
    GT_STORE_P(self->field_08 , cursor + 1);
    GT_STORE_P(self->field_0c , end);
    if (length >= 0)
        GT_STORE_P(self->field_0c , end + ((2u - gt_ptr_misalign(end, 2)) & 1u));
}
