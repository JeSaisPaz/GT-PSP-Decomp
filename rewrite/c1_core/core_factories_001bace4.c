/* GT PSP EBOOT 0x001bace4 - make size 0x2e0 align 4, ctor 0x001bac50, init 0x001dd19c */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_001bac50(void *);
extern u32 ext_001dd19c(void *, GT_PTR32(void) *);

u32 core_factories_001bace4(void *out)
{
    void *object = ext_00257c20(0x2e0, 4);
    ext_001bac50(object);
    return ext_001dd19c(out, (GT_PTR32(void) *) &object);
}
