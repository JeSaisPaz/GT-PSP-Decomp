/* GT PSP EBOOT 0x001bea38 - make size 0xe0 align 4, ctor 0x001bdd64, init 0x0020bd20 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_001bdd64(void *);
extern u32 ext_0020bd20(void *, GT_PTR32(void) *);

u32 core_factories_001bea38(void *out)
{
    void *object = ext_00257c20(0xe0, 4);
    ext_001bdd64(object);
    return ext_0020bd20(out, (GT_PTR32(void) *) &object);
}
