/* GT PSP EBOOT 0x00029918 - make size 0x20 align 4, ctor 0x00029838, init 0x00226218 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_00029838(void *);
extern u32 ext_00226218(void *, GT_PTR32(void) *);

u32 core_factories_00029918(void *out)
{
    void *object = ext_00257c20(0x20, 4);
    ext_00029838(object);
    return ext_00226218(out, (GT_PTR32(void) *) &object);
}
