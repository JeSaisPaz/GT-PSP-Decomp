/* GT PSP EBOOT 0x00196360 - make size 0x140 align 4, ctor 0x00196300, init 0x001f85d0 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_00196300(void *);
extern u32 ext_001f85d0(void *, GT_PTR32(void) *);

u32 core_factories_00196360(void *out)
{
    void *object = ext_00257c20(0x140, 4);
    ext_00196300(object);
    return ext_001f85d0(out, (GT_PTR32(void) *) &object);
}
