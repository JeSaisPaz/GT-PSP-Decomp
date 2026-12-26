/* GT PSP EBOOT 0x00033980 - make size 0x14 align 4, ctor 0x00033468, init 0x00272ab4 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_00033468(void *);
extern u32 ext_00272ab4(void *, GT_PTR32(void) *);

u32 core_factories_00033980(void *out)
{
    void *object = ext_00257c20(0x14, 4);
    ext_00033468(object);
    return ext_00272ab4(out, (GT_PTR32(void) *) &object);
}
