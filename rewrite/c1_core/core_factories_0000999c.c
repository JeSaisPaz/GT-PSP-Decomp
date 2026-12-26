/* GT PSP EBOOT 0x0000999c - assign new object via factory 0x0000994c */
#include "c1_core.h"

extern void ext_0000994c(GtCoreHolder *);
extern void ext_00257ad8(GtCoreHolder *, void *);
extern u32 ext_002579ec(GtCoreHolder *);

u32 core_factories_0000999c(GtCoreHolder *out)
{
    GtCoreHolder tmp;
    ext_0000994c(&tmp);
    if (out != &tmp)
        ext_00257ad8(out, GT_LOAD_P(void, tmp.value));
    return ext_002579ec(&tmp);
}
