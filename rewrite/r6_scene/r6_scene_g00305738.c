/* GT PSP EBOOT 0x00305738 - r6_scene_g00305738 */
#include "r6_scene.h"

typedef struct R6SceneF00305738_self {
    u32 field_0;
    u32 field_4;
    u8 pad_008[10];
    u8 field_12;
    u8 pad_013[53];
    u8 field_48;
} R6SceneF00305738_self;
_Static_assert(__builtin_offsetof(R6SceneF00305738_self, field_0) == 0, "r6scenef00305738_self field_0");
_Static_assert(__builtin_offsetof(R6SceneF00305738_self, field_4) == 4, "r6scenef00305738_self field_4");
_Static_assert(__builtin_offsetof(R6SceneF00305738_self, field_12) == 18, "r6scenef00305738_self field_12");
_Static_assert(__builtin_offsetof(R6SceneF00305738_self, field_48) == 72, "r6scenef00305738_self field_48");
_Static_assert(sizeof(R6SceneF00305738_self) >= 73, "r6scenef00305738_self size");

extern void r6_scene_ext_003304b0(const void *a0);

void r6_scene_g00305738(R6SceneF00305738_self * self);

void r6_scene_g00305738(R6SceneF00305738_self * self)
{
    self->field_0 = 0;
    self->field_4 = 0;
    r6_scene_ext_003304b0(&self->field_48);
    return;
}
