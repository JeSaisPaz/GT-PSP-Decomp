/* GT PSP EBOOT 0x001b27fc - make size 0x180 align 4, ctor 0x001b2698, init 0x0019e74c */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_001b2698(void *);
extern u32 ext_0019e74c(void *, GT_PTR32(void) *);

u32 core_factories_001b27fc(void *out)
{
    void *object = ext_00257c20(0x180, 4);
    ext_001b2698(object);
    return ext_0019e74c(out, (GT_PTR32(void) *) &object);
}
