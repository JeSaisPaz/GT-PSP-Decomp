/* GT PSP EBOOT 0x00235d1c - make size 0x14c align 4, ctor 0x002358f4, init 0x00272ab4 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_002358f4(void *);
extern u32 ext_00272ab4(void *, GT_PTR32(void) *);

u32 core_factories_00235d1c(void *out)
{
    void *object = ext_00257c20(0x14c, 4);
    ext_002358f4(object);
    return ext_00272ab4(out, (GT_PTR32(void) *) &object);
}
