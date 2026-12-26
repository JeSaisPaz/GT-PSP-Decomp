/* GT PSP EBOOT 0x001b0108 - make size 0x130 align 4, ctor 0x001b0098, init 0x001fd3d0 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_001b0098(void *);
extern u32 ext_001fd3d0(void *, GT_PTR32(void) *);

u32 core_factories_001b0108(void *out)
{
    void *object = ext_00257c20(0x130, 4);
    ext_001b0098(object);
    return ext_001fd3d0(out, (GT_PTR32(void) *) &object);
}
