/* GT PSP EBOOT 0x00190adc - make size 0x120 align 4, ctor 0x00190660, init 0x001fd3d0 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_00190660(void *);
extern u32 ext_001fd3d0(void *, GT_PTR32(void) *);

u32 core_factories_00190adc(void *out)
{
    void *object = ext_00257c20(0x120, 4);
    ext_00190660(object);
    return ext_001fd3d0(out, (GT_PTR32(void) *) &object);
}
