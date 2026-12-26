/* GT PSP EBOOT 0x0023c294 - assign new object via factory 0x0023c244 */
#include "c1_core.h"

extern void ext_0023c244(GtCoreHolder *);
extern void ext_00257ad8(GtCoreHolder *, void *);
extern u32 ext_002579ec(GtCoreHolder *);

u32 core_factories_0023c294(GtCoreHolder *out)
{
    GtCoreHolder tmp;
    ext_0023c244(&tmp);
    if (out != &tmp)
        ext_00257ad8(out, GT_LOAD_P(void, tmp.value));
    return ext_002579ec(&tmp);
}
