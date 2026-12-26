/* GT PSP EBOOT 0x00179fbc - make size 0x38 align 4, ctor 0x001798d0, init 0x00272ab4 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_001798d0(void *);
extern u32 ext_00272ab4(void *, GT_PTR32(void) *);

u32 core_factories_00179fbc(void *out)
{
    void *object = ext_00257c20(0x38, 4);
    ext_001798d0(object);
    return ext_00272ab4(out, (GT_PTR32(void) *) &object);
}
