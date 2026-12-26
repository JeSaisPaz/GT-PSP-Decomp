/* GT PSP EBOOT 0x001b2b2c - assign new object via factory 0x001b27fc */
#include "c1_core.h"

extern void ext_001b27fc(GtCoreHolder *);
extern void ext_00257ad8(GtCoreHolder *, void *);
extern u32 ext_002579ec(GtCoreHolder *);

u32 core_factories_001b2b2c(GtCoreHolder *out)
{
    GtCoreHolder tmp;
    ext_001b27fc(&tmp);
    if (out != &tmp)
        ext_00257ad8(out, GT_LOAD_P(void, tmp.value));
    return ext_002579ec(&tmp);
}
