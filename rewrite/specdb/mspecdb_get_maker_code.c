/* GT PSP EBOOT 0x00039cd8 - Return the script tuner/maker code string. */
#include "specdb.h"

void mspecdb_get_maker_code(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        char buf[256];
        const char *name = mspecdb_helper_37820(argc, (GT_PTR32(void) *)argv);
        gt_snprintf(buf, 0x100, "maker_%s", name);
        specdb_ret_string(ret, buf);
    }
}
