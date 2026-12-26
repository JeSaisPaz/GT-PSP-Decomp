/* GT PSP EBOOT 0x0017a00c - assign new object via factory 0x00179fbc */
#include "c1_core.h"

extern void ext_00179fbc(GtCoreHolder *);
extern void ext_00257ad8(GtCoreHolder *, void *);
extern u32 ext_002579ec(GtCoreHolder *);

u32 core_factories_0017a00c(GtCoreHolder *out)
{
    GtCoreHolder tmp;
    ext_00179fbc(&tmp);
    if (out != &tmp)
        ext_00257ad8(out, GT_LOAD_P(void, tmp.value));
    return ext_002579ec(&tmp);
}
