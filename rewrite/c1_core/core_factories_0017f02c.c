/* GT PSP EBOOT 0x0017f02c - make size 0x240 align 4, ctor 0x0017eea8, init 0x00165190 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_0017eea8(void *);
extern u32 ext_00165190(void *, GT_PTR32(void) *);

u32 core_factories_0017f02c(void *out)
{
    void *object = ext_00257c20(0x240, 4);
    ext_0017eea8(object);
    return ext_00165190(out, (GT_PTR32(void) *) &object);
}
