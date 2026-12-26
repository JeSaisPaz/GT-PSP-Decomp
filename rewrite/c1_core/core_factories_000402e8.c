/* GT PSP EBOOT 0x000402e8 - make size 0x1c align 4, ctor 0x00040238, init 0x00272ab4 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_00040238(void *);
extern u32 ext_00272ab4(void *, GT_PTR32(void) *);

u32 core_factories_000402e8(void *out)
{
    void *object = ext_00257c20(0x1c, 4);
    ext_00040238(object);
    return ext_00272ab4(out, (GT_PTR32(void) *) &object);
}
