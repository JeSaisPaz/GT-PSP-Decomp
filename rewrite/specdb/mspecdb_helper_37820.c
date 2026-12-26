/* GT PSP EBOOT 0x00037820 - Resolve a script value to a maker label. */
#include "specdb.h"

const char *mspecdb_helper_37820(s32 argc, GT_PTR32(void) *argv)
{
    u32 out1 = 0;
    u32 out2 = 0;
    mspecdb_initialize_impl(argc, argv, &out1, &out2);
    return specdb_maker_name_from_id(out1);
}
