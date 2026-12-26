/* GT PSP EBOOT 0x0023a6bc - assign new object via factory 0x0023a66c */
#include "c1_core.h"

extern void ext_0023a66c(GtCoreHolder *);
extern void ext_00257ad8(GtCoreHolder *, void *);
extern u32 ext_002579ec(GtCoreHolder *);

u32 core_factories_0023a6bc(GtCoreHolder *out)
{
    GtCoreHolder tmp;
    ext_0023a66c(&tmp);
    if (out != &tmp)
        ext_00257ad8(out, GT_LOAD_P(void, tmp.value));
    return ext_002579ec(&tmp);
}
