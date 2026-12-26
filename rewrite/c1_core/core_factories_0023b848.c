/* GT PSP EBOOT 0x0023b848 - make size 0x98 align 4, ctor 0x0023aa24, init 0x00272ab4 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_0023aa24(void *);
extern u32 ext_00272ab4(void *, GT_PTR32(void) *);

u32 core_factories_0023b848(void *out)
{
    void *object = ext_00257c20(0x98, 4);
    ext_0023aa24(object);
    return ext_00272ab4(out, (GT_PTR32(void) *) &object);
}
