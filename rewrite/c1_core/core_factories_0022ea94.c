/* GT PSP EBOOT 0x0022ea94 - make size 0x430 align 4, ctor 0x0022ea40, init 0x00272ab4 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_0022ea40(void *);
extern u32 ext_00272ab4(void *, GT_PTR32(void) *);

u32 core_factories_0022ea94(void *out)
{
    void *object = ext_00257c20(0x430, 4);
    ext_0022ea40(object);
    return ext_00272ab4(out, (GT_PTR32(void) *) &object);
}
