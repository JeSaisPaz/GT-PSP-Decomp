/* GT PSP EBOOT 0x00197c8c - make size 0x48 align 4, ctor 0x00197c2c, init 0x0016fd98 */
#include "c1_core.h"

extern void *ext_00257c20(u32, u32);
extern void ext_00197c2c(void *);
extern u32 ext_0016fd98(void *, GT_PTR32(void) *);

u32 core_factories_00197c8c(void *out)
{
    void *object = ext_00257c20(0x48, 4);
    ext_00197c2c(object);
    return ext_0016fd98(out, (GT_PTR32(void) *) &object);
}
