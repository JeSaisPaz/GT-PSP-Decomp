/* GT PSP EBOOT 0x0023d48c - assign new object via factory 0x0023d0c8 */
#include "c1_core.h"

extern void ext_0023d0c8(GtCoreHolder *);
extern void ext_00257ad8(GtCoreHolder *, void *);
extern u32 ext_002579ec(GtCoreHolder *);

u32 core_factories_0023d48c(GtCoreHolder *out)
{
    GtCoreHolder tmp;
    ext_0023d0c8(&tmp);
    if (out != &tmp)
        ext_00257ad8(out, GT_LOAD_P(void, tmp.value));
    return ext_002579ec(&tmp);
}
