/* GT PSP EBOOT 0x00194758 - make size 0x190 align 4, ctor 0x0019465c, init 0x001908f4 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_0019465c(void *);
extern u32 ext_001908f4(void *, GT_PTR32(void) *);

u32 core_factories_00194758(void *out)
{
    void *object = ext_00257c20(0x190, 4);
    ext_0019465c(object);
    return ext_001908f4(out, (GT_PTR32(void) *) &object);
}
