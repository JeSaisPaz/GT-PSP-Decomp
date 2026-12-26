/* GT PSP EBOOT 0x00233c7c - assign new object via factory 0x00233c2c */
#include "c1_core.h"

extern void ext_00233c2c(GtCoreHolder *);
extern void ext_00257ad8(GtCoreHolder *, void *);
extern u32 ext_002579ec(GtCoreHolder *);

u32 core_factories_00233c7c(GtCoreHolder *out)
{
    GtCoreHolder tmp;
    ext_00233c2c(&tmp);
    if (out != &tmp)
        ext_00257ad8(out, GT_LOAD_P(void, tmp.value));
    return ext_002579ec(&tmp);
}
