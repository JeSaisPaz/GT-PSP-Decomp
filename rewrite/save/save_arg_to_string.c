/* GT PSP EBOOT 0x00219460 - convert a script value to a ref-counted value. */
#include "save.h"

u32 save_arg_to_string(void *out, const void *value)
{
    void *v = GT_LOAD_P(void, *(GT_PTR32(void) const *)value);
    u32 ok;

    if (v != 0) {
        ok = FUN_00272f20((GtHObject *)v, save_module_hvalue_thunk());
        if (ok == 0) {
            GT_PTR32(void) tmp[4] = {0, 0, 0, 0};
            FUN_00272aa0(tmp);
            if (GT_LOAD_P(void, tmp[0]) != 0)
                FUN_00257ad8(out, GT_LOAD_P(void, tmp[0]));
            FUN_002579ec(tmp);
            return GT_LOAD_P(void, tmp[0]) != 0;
        }
        v = GT_LOAD_P(void, *(GT_PTR32(void) const *)value);
    }
    FUN_00257ad8(out, v);
    return 1;
}
