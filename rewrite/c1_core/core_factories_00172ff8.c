/* GT PSP EBOOT 0x00172ff8 - make size 0x140 align 4, ctor 0x00172d54, init 0x001fa8d8 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_00172d54(void *);
extern u32 ext_001fa8d8(void *, GT_PTR32(void) *);

u32 core_factories_00172ff8(void *out)
{
    void *object = ext_00257c20(0x140, 4);
    ext_00172d54(object);
    return ext_001fa8d8(out, (GT_PTR32(void) *) &object);
}
