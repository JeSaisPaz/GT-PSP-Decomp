/* GT PSP EBOOT 0x0023543c - make size 0xd8 align 4, ctor 0x00234a70, init 0x00272ab4 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_00234a70(void *);
extern u32 ext_00272ab4(void *, GT_PTR32(void) *);

u32 core_factories_0023543c(void *out)
{
    void *object = ext_00257c20(0xd8, 4);
    ext_00234a70(object);
    return ext_00272ab4(out, (GT_PTR32(void) *) &object);
}
