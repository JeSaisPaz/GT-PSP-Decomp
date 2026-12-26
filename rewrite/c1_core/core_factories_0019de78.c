/* GT PSP EBOOT 0x0019de78 - make size 0xb8 align 4, ctor 0x0019dda4, init 0x001d4a60 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_0019dda4(void *);
extern u32 ext_001d4a60(void *, GT_PTR32(void) *);

u32 core_factories_0019de78(void *out)
{
    void *object = ext_00257c20(0xb8, 4);
    ext_0019dda4(object);
    return ext_001d4a60(out, (GT_PTR32(void) *) &object);
}
