/* GT PSP EBOOT 0x001b5878 - make size 0x80 align 4, ctor 0x001b532c, init 0x001b6c44 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_001b532c(void *);
extern u32 ext_001b6c44(void *, GT_PTR32(void) *);

u32 core_factories_001b5878(void *out)
{
    void *object = ext_00257c20(0x80, 4);
    ext_001b532c(object);
    return ext_001b6c44(out, (GT_PTR32(void) *) &object);
}
