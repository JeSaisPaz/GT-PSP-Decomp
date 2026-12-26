/* GT PSP EBOOT 0x00039f78 - Return the tuner label string. */
#include "specdb.h"

void mspecdb_get_tuner_label(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        char buf[256];
        const char *name = mspecdb_helper_377f8(argc, (GT_PTR32(void) *)argv);
        gt_snprintf(buf, 0x100, "%s", name);
        specdb_ret_string(ret, buf);
    }
}
