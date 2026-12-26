/* GT PSP EBOOT 0x002d00bc - r6_scene_g002d00bc */
#include "r6_scene.h"

typedef struct R6SceneF002d00bc_self {
    GT_PTR32(const void) field_0;
    u8 pad_004[96];
    u32 field_64;
    u32 field_68;
    u32 field_6c;
    u32 field_70;
} R6SceneF002d00bc_self;
#if GT_GUEST_LAYOUT
_Static_assert(__builtin_offsetof(R6SceneF002d00bc_self, field_0) == 0, "r6scenef002d00bc_self field_0");
_Static_assert(__builtin_offsetof(R6SceneF002d00bc_self, field_64) == 100, "r6scenef002d00bc_self field_64");
_Static_assert(__builtin_offsetof(R6SceneF002d00bc_self, field_68) == 104, "r6scenef002d00bc_self field_68");
_Static_assert(__builtin_offsetof(R6SceneF002d00bc_self, field_6c) == 108, "r6scenef002d00bc_self field_6c");
_Static_assert(__builtin_offsetof(R6SceneF002d00bc_self, field_70) == 112, "r6scenef002d00bc_self field_70");
_Static_assert(sizeof(R6SceneF002d00bc_self) >= 116, "r6scenef002d00bc_self size");
#endif

extern const u8 r6_scene_xv_004d2da8[];
extern void r6_scene_ext_002d03c0(const void *a0);

void r6_scene_g002d00bc(R6SceneF002d00bc_self * self);

void r6_scene_g002d00bc(R6SceneF002d00bc_self * self)
{
    r6_scene_ext_002d03c0(self);
    GT_STORE_P(self->field_0 , r6_scene_xv_004d2da8);
    self->field_68 = 0xffffffffu;
    self->field_70 = 0;
    self->field_64 = 0;
    self->field_6c = 0;
    return;
}
