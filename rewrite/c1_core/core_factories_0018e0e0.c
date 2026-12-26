/* GT PSP EBOOT 0x0018e0e0 - make size 0xa4 align 4, ctor 0x0018db54, init 0x001fbc94 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_0018db54(void *);
extern u32 ext_001fbc94(void *, GT_PTR32(void) *);

u32 core_factories_0018e0e0(void *out)
{
    void *object = ext_00257c20(0xa4, 4);
    ext_0018db54(object);
    return ext_001fbc94(out, (GT_PTR32(void) *) &object);
}
