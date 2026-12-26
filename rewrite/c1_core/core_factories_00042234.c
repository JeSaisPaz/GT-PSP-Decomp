/* GT PSP EBOOT 0x00042234 - assign new object via factory 0x000421e4 */
#include "c1_core.h"

extern void ext_000421e4(GtCoreHolder *);
extern void ext_00257ad8(GtCoreHolder *, void *);
extern u32 ext_002579ec(GtCoreHolder *);

u32 core_factories_00042234(GtCoreHolder *out)
{
    GtCoreHolder tmp;
    ext_000421e4(&tmp);
    if (out != &tmp)
        ext_00257ad8(out, GT_LOAD_P(void, tmp.value));
    return ext_002579ec(&tmp);
}
