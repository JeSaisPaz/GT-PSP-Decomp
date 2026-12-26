/* GT PSP EBOOT 0x00033a2c - assign new object via factory 0x00033980 */
#include "c1_core.h"

extern void ext_00033980(GtCoreHolder *);
extern void ext_00257ad8(GtCoreHolder *, void *);
extern u32 ext_002579ec(GtCoreHolder *);

u32 core_factories_00033a2c(GtCoreHolder *out)
{
    GtCoreHolder tmp;
    ext_00033980(&tmp);
    if (out != &tmp)
        ext_00257ad8(out, GT_LOAD_P(void, tmp.value));
    return ext_002579ec(&tmp);
}
