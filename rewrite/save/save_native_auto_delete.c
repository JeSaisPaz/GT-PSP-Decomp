/* GT PSP EBOOT 0x0021A430 - MSaveDataUtilPSP autoDelete native. */
#include "save.h"

u32 save_native_auto_delete(void *out, GtHObject *self, s32 argc, GT_PTR32(GtHObject) *args)
{
    void *self_val = 0;

    save_arg_to_string_wrap_a(&self_val, (void *)self);
    if (self_val == 0)
        FUN_00257b7c(gt_save_str_004a6370);
    FUN_002579ec(&self_val);
    return save_native_delete(9, out, self, argc, args);
}
