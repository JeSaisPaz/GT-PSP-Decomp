/* GT PSP EBOOT 0x0021AB54 - wrapper factory callback. */
#include "save.h"

u32 save_wrapper_new_b(void *out)
{
    GT_PTR32(void) local[4] = {0, 0, 0, 0};

    save_wrapper_new_a(local);
    if (out != local)
        FUN_00257ad8(out, GT_LOAD_P(void, local[0]));
    return FUN_002579ec(local);
}
