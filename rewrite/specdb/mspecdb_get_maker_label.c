/* GT PSP EBOOT 0x00039db8 - Return the maker label string. */
#include "specdb.h"

void mspecdb_get_maker_label(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        char buf[256];
        const char *name = mspecdb_helper_37820(argc, (GT_PTR32(void) *)argv);
        gt_snprintf(buf, 0x100, "%s", name);
        specdb_ret_string(ret, buf);
    }
}
