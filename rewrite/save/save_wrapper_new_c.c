/* GT PSP EBOOT 0x0021AB94 - second wrapper factory. */
#include "save.h"

u32 save_wrapper_new_c(void *out)
{
    GT_PTR32(void) local[4] = {0, 0, 0, 0};
    GtSaveUtilWrapper *w = FUN_00257c20(0x1C, 4);

    save_wrapper_ctor(w);
    GT_STORE_P(local[0], w);
    return FUN_00257ab8(out, local);
}
