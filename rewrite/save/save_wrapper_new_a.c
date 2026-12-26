/* GT PSP EBOOT 0x0021AB04 - allocate the MSaveDataUtilPSP wrapper. */
#include "save.h"

void save_wrapper_new_a(void *out)
{
    GT_PTR32(void) local[4] = {0, 0, 0, 0};
    GtSaveUtilWrapper *w = FUN_00257c20(0x1C, 4);

    save_wrapper_ctor(w);
    GT_STORE_P(local[0], w);
    FUN_00257ab8(out, local);
}
