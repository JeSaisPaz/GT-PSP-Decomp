/* GT PSP EBOOT 0x00006414 - make size 0x120 align 4, ctor 0x00006330, init 0x001fd3d0 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_00006330(void *);
extern u32 ext_001fd3d0(void *, GT_PTR32(void) *);

u32 core_factories_00006414(void *out)
{
    void *object = ext_00257c20(0x120, 4);
    ext_00006330(object);
    return ext_001fd3d0(out, (GT_PTR32(void) *) &object);
}
