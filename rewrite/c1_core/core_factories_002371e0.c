/* GT PSP EBOOT 0x002371e0 - assign new object via factory 0x00236b20 */
#include "c1_core.h"

extern void ext_00236b20(GtCoreHolder *);
extern void ext_00257ad8(GtCoreHolder *, void *);
extern u32 ext_002579ec(GtCoreHolder *);

u32 core_factories_002371e0(GtCoreHolder *out)
{
    GtCoreHolder tmp;
    ext_00236b20(&tmp);
    if (out != &tmp)
        ext_00257ad8(out, GT_LOAD_P(void, tmp.value));
    return ext_002579ec(&tmp);
}
