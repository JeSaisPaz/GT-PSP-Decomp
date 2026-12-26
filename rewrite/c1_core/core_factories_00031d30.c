/* GT PSP EBOOT 0x00031d30 - make size 0xc0 align 4, ctor 0x00031978, init 0x00272ab4 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_00031978(void *);
extern u32 ext_00272ab4(void *, GT_PTR32(void) *);

u32 core_factories_00031d30(void *out)
{
    void *object = ext_00257c20(0xc0, 4);
    ext_00031978(object);
    return ext_00272ab4(out, (GT_PTR32(void) *) &object);
}
