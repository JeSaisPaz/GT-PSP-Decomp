/* GT PSP EBOOT 0x00172ad4 - make size 0x150 align 4, ctor 0x00172830, init 0x0018fbf4 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_00172830(void *);
extern u32 ext_0018fbf4(void *, GT_PTR32(void) *);

u32 core_factories_00172ad4(void *out)
{
    void *object = ext_00257c20(0x150, 4);
    ext_00172830(object);
    return ext_0018fbf4(out, (GT_PTR32(void) *) &object);
}
