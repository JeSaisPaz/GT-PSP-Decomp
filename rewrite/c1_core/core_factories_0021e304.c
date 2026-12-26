/* GT PSP EBOOT 0x0021e304 - make size 0x18 align 4, ctor 0x0021de6c, init 0x00272ab4 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_0021de6c(void *);
extern u32 ext_00272ab4(void *, GT_PTR32(void) *);

u32 core_factories_0021e304(void *out)
{
    void *object = ext_00257c20(0x18, 4);
    ext_0021de6c(object);
    return ext_00272ab4(out, (GT_PTR32(void) *) &object);
}
