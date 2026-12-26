/* GT PSP EBOOT 0x002f4ff0 - store a signed half at +0x20 and notify its owner when it changed. */
#include "r6_scene.h"

typedef struct R6SceneShortNotify {
    GT_PTR32(void) owner;
    u8 pad_004[0x1c];
    s16 field_20;
} R6SceneShortNotify;

#if GT_GUEST_LAYOUT
_Static_assert(sizeof(R6SceneShortNotify) == 0x24, "short notify size");
_Static_assert(__builtin_offsetof(R6SceneShortNotify, field_20) == 0x20, "short notify 20");
#endif

extern void r6_scene_fn_002f4eb4(void *owner, void *);

void r6_scene_set_short_notify(R6SceneShortNotify *self, s32 value);

void r6_scene_set_short_notify(R6SceneShortNotify *self, s32 value)
{
    if (self->field_20 == value)
        return;
    self->field_20 = (s16)value;
    r6_scene_fn_002f4eb4(GT_LOAD_P(void, self->owner), gt_ptr_from_u32(value));
}
