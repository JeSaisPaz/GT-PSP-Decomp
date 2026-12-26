/* GT PSP EBOOT 0x00006814 - make size 0xf0 align 4, ctor 0x00006574, init 0x00165190 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_00006574(void *);
extern u32 ext_00165190(void *, GT_PTR32(void) *);

u32 core_factories_00006814(void *out)
{
    void *object = ext_00257c20(0xf0, 4);
    ext_00006574(object);
    return ext_00165190(out, (GT_PTR32(void) *) &object);
}
