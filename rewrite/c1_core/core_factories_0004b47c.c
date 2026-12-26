/* GT PSP EBOOT 0x0004b47c - assign new object via factory 0x0004b42c */
#include "c1_core.h"

extern void ext_0004b42c(GtCoreHolder *);
extern void ext_00257ad8(GtCoreHolder *, void *);
extern u32 ext_002579ec(GtCoreHolder *);

u32 core_factories_0004b47c(GtCoreHolder *out)
{
    GtCoreHolder tmp;
    ext_0004b42c(&tmp);
    if (out != &tmp)
        ext_00257ad8(out, GT_LOAD_P(void, tmp.value));
    return ext_002579ec(&tmp);
}
