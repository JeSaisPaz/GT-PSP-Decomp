/* GT PSP EBOOT 0x00031710 - make size 0x88 align 4, ctor 0x00031550, init 0x0020bd20 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_00031550(void *);
extern u32 ext_0020bd20(void *, GT_PTR32(void) *);

u32 core_factories_00031710(void *out)
{
    void *object = ext_00257c20(0x88, 4);
    ext_00031550(object);
    return ext_0020bd20(out, (GT_PTR32(void) *) &object);
}
