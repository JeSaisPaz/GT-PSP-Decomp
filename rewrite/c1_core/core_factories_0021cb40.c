/* GT PSP EBOOT 0x0021cb40 - make size 0x20 align 4, ctor 0x0021ca68, init 0x00272ab4 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_0021ca68(void *);
extern u32 ext_00272ab4(void *, GT_PTR32(void) *);

u32 core_factories_0021cb40(void *out)
{
    void *object = ext_00257c20(0x20, 4);
    ext_0021ca68(object);
    return ext_00272ab4(out, (GT_PTR32(void) *) &object);
}
