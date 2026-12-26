/* GT PSP EBOOT 0x001b0cc0 - make size 0x240 align 4, ctor 0x001b0a84, init 0x001dd19c */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_001b0a84(void *);
extern u32 ext_001dd19c(void *, GT_PTR32(void) *);

u32 core_factories_001b0cc0(void *out)
{
    void *object = ext_00257c20(0x240, 4);
    ext_001b0a84(object);
    return ext_001dd19c(out, (GT_PTR32(void) *) &object);
}
