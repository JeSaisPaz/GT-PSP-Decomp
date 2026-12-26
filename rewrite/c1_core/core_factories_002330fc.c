/* GT PSP EBOOT 0x002330fc - assign new object via factory 0x002330ac */
#include "c1_core.h"

extern void ext_002330ac(GtCoreHolder *);
extern void ext_00257ad8(GtCoreHolder *, void *);
extern u32 ext_002579ec(GtCoreHolder *);

u32 core_factories_002330fc(GtCoreHolder *out)
{
    GtCoreHolder tmp;
    ext_002330ac(&tmp);
    if (out != &tmp)
        ext_00257ad8(out, GT_LOAD_P(void, tmp.value));
    return ext_002579ec(&tmp);
}
