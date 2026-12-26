/* GT PSP EBOOT 0x00235d6c - assign new object via factory 0x00235d1c */
#include "c1_core.h"

extern void ext_00235d1c(GtCoreHolder *);
extern void ext_00257ad8(GtCoreHolder *, void *);
extern u32 ext_002579ec(GtCoreHolder *);

u32 core_factories_00235d6c(GtCoreHolder *out)
{
    GtCoreHolder tmp;
    ext_00235d1c(&tmp);
    if (out != &tmp)
        ext_00257ad8(out, GT_LOAD_P(void, tmp.value));
    return ext_002579ec(&tmp);
}
