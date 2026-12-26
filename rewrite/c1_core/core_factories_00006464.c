/* GT PSP EBOOT 0x00006464 - assign new object via factory 0x00006414 */
#include "c1_core.h"

extern void ext_00006414(GtCoreHolder *);
extern void ext_00257ad8(GtCoreHolder *, void *);
extern u32 ext_002579ec(GtCoreHolder *);

u32 core_factories_00006464(GtCoreHolder *out)
{
    GtCoreHolder tmp;
    ext_00006414(&tmp);
    if (out != &tmp)
        ext_00257ad8(out, GT_LOAD_P(void, tmp.value));
    return ext_002579ec(&tmp);
}
