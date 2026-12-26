/* GT PSP EBOOT 0x001b0d10 - assign new object via factory 0x001b0cc0 */
#include "c1_core.h"

extern void ext_001b0cc0(GtCoreHolder *);
extern void ext_00257ad8(GtCoreHolder *, void *);
extern u32 ext_002579ec(GtCoreHolder *);

u32 core_factories_001b0d10(GtCoreHolder *out)
{
    GtCoreHolder tmp;
    ext_001b0cc0(&tmp);
    if (out != &tmp)
        ext_00257ad8(out, GT_LOAD_P(void, tmp.value));
    return ext_002579ec(&tmp);
}
