/* GT PSP EBOOT 0x00197cdc - assign new object via factory 0x00197c8c */
#include "c1_core.h"

extern void ext_00197c8c(GtCoreHolder *);
extern void ext_00257ad8(GtCoreHolder *, void *);
extern u32 ext_002579ec(GtCoreHolder *);

u32 core_factories_00197cdc(GtCoreHolder *out)
{
    GtCoreHolder tmp;
    ext_00197c8c(&tmp);
    if (out != &tmp)
        ext_00257ad8(out, GT_LOAD_P(void, tmp.value));
    return ext_002579ec(&tmp);
}
