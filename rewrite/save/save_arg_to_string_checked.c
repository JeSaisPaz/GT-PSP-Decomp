/* GT PSP EBOOT 0x0021958C - checked value conversion. */
#include "save.h"

u32 save_arg_to_string_checked(void *out, const void *value)
{
    void *v = GT_LOAD_P(void, *(GT_PTR32(void) const *)value);
    if (v != 0) {
        if (FUN_00272f20((GtHObject *)v, save_module_hvalue_thunk()) != 0) {
            FUN_00257ad8(out, GT_LOAD_P(void, *(GT_PTR32(void) const *)value));
            return 1;
        }
    }
    return 0;
}
