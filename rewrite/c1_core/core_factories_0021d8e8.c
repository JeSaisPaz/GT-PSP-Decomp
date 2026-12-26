/* GT PSP EBOOT 0x0021d8e8 - assign new object via factory 0x0021d690 */
#include "c1_core.h"

extern void ext_0021d690(GtCoreHolder *);
extern void ext_00257ad8(GtCoreHolder *, void *);
extern u32 ext_002579ec(GtCoreHolder *);

u32 core_factories_0021d8e8(GtCoreHolder *out)
{
    GtCoreHolder tmp;
    ext_0021d690(&tmp);
    if (out != &tmp)
        ext_00257ad8(out, GT_LOAD_P(void, tmp.value));
    return ext_002579ec(&tmp);
}
