/* GT PSP EBOOT 0x001bbeb0 - assign new object via factory 0x001bace4 */
#include "c1_core.h"

extern void ext_001bace4(GtCoreHolder *);
extern void ext_00257ad8(GtCoreHolder *, void *);
extern u32 ext_002579ec(GtCoreHolder *);

u32 core_factories_001bbeb0(GtCoreHolder *out)
{
    GtCoreHolder tmp;
    ext_001bace4(&tmp);
    if (out != &tmp)
        ext_00257ad8(out, GT_LOAD_P(void, tmp.value));
    return ext_002579ec(&tmp);
}
