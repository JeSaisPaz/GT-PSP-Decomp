/* GT PSP EBOOT 0x0023f1f8 - make size 0x48 align 4, ctor 0x0023f180, init 0x00272ab4 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_0023f180(void *);
extern u32 ext_00272ab4(void *, GT_PTR32(void) *);

u32 core_factories_0023f1f8(void *out)
{
    void *object = ext_00257c20(0x48, 4);
    ext_0023f180(object);
    return ext_00272ab4(out, (GT_PTR32(void) *) &object);
}
