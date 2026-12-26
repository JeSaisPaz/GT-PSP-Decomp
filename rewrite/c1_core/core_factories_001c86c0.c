/* GT PSP EBOOT 0x001c86c0 - make size 0x18 align 4, ctor 0x001c8678, init 0x00257ab8 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_001c8678(void *);
extern u32 ext_00257ab8(void *, GT_PTR32(void) *);

u32 core_factories_001c86c0(void *out)
{
    void *object = ext_00257c20(0x18, 4);
    ext_001c8678(object);
    return ext_00257ab8(out, (GT_PTR32(void) *) &object);
}
