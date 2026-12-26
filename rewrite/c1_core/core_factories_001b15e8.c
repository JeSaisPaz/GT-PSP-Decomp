/* GT PSP EBOOT 0x001b15e8 - make size 0xa0 align 4, ctor 0x001b1048, init 0x001fbc94 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_001b1048(void *);
extern u32 ext_001fbc94(void *, GT_PTR32(void) *);

u32 core_factories_001b15e8(void *out)
{
    void *object = ext_00257c20(0xa0, 4);
    ext_001b1048(object);
    return ext_001fbc94(out, (GT_PTR32(void) *) &object);
}
