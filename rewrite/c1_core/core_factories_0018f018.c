/* GT PSP EBOOT 0x0018f018 - make size 0x140 align 4, ctor 0x0018efc0, init 0x00209868 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_0018efc0(void *);
extern u32 ext_00209868(void *, GT_PTR32(void) *);

u32 core_factories_0018f018(void *out)
{
    void *object = ext_00257c20(0x140, 4);
    ext_0018efc0(object);
    return ext_00209868(out, (GT_PTR32(void) *) &object);
}
