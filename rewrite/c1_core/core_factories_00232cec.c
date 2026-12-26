/* GT PSP EBOOT 0x00232cec - assign new object via factory 0x00232c3c */
#include "c1_core.h"

extern void ext_00232c3c(GtCoreHolder *);
extern void ext_00257ad8(GtCoreHolder *, void *);
extern u32 ext_002579ec(GtCoreHolder *);

u32 core_factories_00232cec(GtCoreHolder *out)
{
    GtCoreHolder tmp;
    ext_00232c3c(&tmp);
    if (out != &tmp)
        ext_00257ad8(out, GT_LOAD_P(void, tmp.value));
    return ext_002579ec(&tmp);
}
