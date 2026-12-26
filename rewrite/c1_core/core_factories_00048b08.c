/* GT PSP EBOOT 0x00048b08 - make size 0x28 align 4, ctor 0x000484e4, init 0x00272ab4 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_000484e4(void *);
extern u32 ext_00272ab4(void *, GT_PTR32(void) *);

u32 core_factories_00048b08(void *out)
{
    void *object = ext_00257c20(0x28, 4);
    ext_000484e4(object);
    return ext_00272ab4(out, (GT_PTR32(void) *) &object);
}
