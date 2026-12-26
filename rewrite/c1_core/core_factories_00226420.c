/* GT PSP EBOOT 0x00226420 - make size 0x18 align 4, ctor 0x00226188, init 0x00272ab4 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_00226188(void *);
extern u32 ext_00272ab4(void *, GT_PTR32(void) *);

u32 core_factories_00226420(void *out)
{
    void *object = ext_00257c20(0x18, 4);
    ext_00226188(object);
    return ext_00272ab4(out, (GT_PTR32(void) *) &object);
}
