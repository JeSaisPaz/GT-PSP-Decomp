/* GT PSP EBOOT 0x0019a024 - make size 0x170 align 4, ctor 0x00199908, init 0x0019e74c */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_00199908(void *);
extern u32 ext_0019e74c(void *, GT_PTR32(void) *);

u32 core_factories_0019a024(void *out)
{
    void *object = ext_00257c20(0x170, 4);
    ext_00199908(object);
    return ext_0019e74c(out, (GT_PTR32(void) *) &object);
}
