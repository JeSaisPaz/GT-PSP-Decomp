/* GT PSP EBOOT 0x001cc860 - make size 0x1d0 align 4, ctor 0x001cc704, init 0x0019137c */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_001cc704(void *);
extern u32 ext_0019137c(void *, GT_PTR32(void) *);

u32 core_factories_001cc860(void *out)
{
    void *object = ext_00257c20(0x1d0, 4);
    ext_001cc704(object);
    return ext_0019137c(out, (GT_PTR32(void) *) &object);
}
