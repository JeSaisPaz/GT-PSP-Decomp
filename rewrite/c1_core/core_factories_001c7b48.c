/* GT PSP EBOOT 0x001c7b48 - make size 0x170 align 4, ctor 0x001c7ab4, init 0x00209868 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_001c7ab4(void *);
extern u32 ext_00209868(void *, GT_PTR32(void) *);

u32 core_factories_001c7b48(void *out)
{
    void *object = ext_00257c20(0x170, 4);
    ext_001c7ab4(object);
    return ext_00209868(out, (GT_PTR32(void) *) &object);
}
