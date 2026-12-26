/* GT PSP EBOOT 0x00226470 - assign new object via factory 0x00226420 */
#include "c1_core.h"

extern void ext_00226420(GtCoreHolder *);
extern void ext_00257ad8(GtCoreHolder *, void *);
extern u32 ext_002579ec(GtCoreHolder *);

u32 core_factories_00226470(GtCoreHolder *out)
{
    GtCoreHolder tmp;
    ext_00226420(&tmp);
    if (out != &tmp)
        ext_00257ad8(out, GT_LOAD_P(void, tmp.value));
    return ext_002579ec(&tmp);
}
