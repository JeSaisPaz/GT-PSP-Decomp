/* GT PSP EBOOT 0x001a1cf0 - make size 0x190 align 4, ctor 0x001a1bcc, init 0x0019e74c */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_001a1bcc(void *);
extern u32 ext_0019e74c(void *, GT_PTR32(void) *);

u32 core_factories_001a1cf0(void *out)
{
    void *object = ext_00257c20(0x190, 4);
    ext_001a1bcc(object);
    return ext_0019e74c(out, (GT_PTR32(void) *) &object);
}
