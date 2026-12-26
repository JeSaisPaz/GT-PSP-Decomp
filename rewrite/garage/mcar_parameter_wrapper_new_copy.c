/* GT PSP EBOOT 0x00053e1c - MCarParameter script wrapper constructor from a source handle (variant) */
#include "gtparams.h"

extern u8 DAT_005711e0;
extern GT_PTR32(void) DAT_005711e8;
extern char PTR_FUN_004b9238[];
extern char PTR_FUN_004bb2d8[];

void mcar_parameter_wrapper_new_copy(GtScriptObject *self, const CarParameterHandle *src, u32 flag_word)
{
    u8 flag = (u8) flag_word;
    CarParameterHandle *handle;
    s32 init;

    FUN_00272acc(self);
    GT_STORE_P(self->vtbl , (const void *)PTR_FUN_004b9238);
    handle = (CarParameterHandle *)gt_guest_alloc(8u);
    FUN_000a3b3c(handle, src, flag);
    GT_STORE_P(self->engine , handle);
    if (DAT_005711e0 == 0) {
        init = FUN_0036041c(&DAT_005711e0);
        if (init != 0) {
            GT_STORE_P(DAT_005711e8, (void *)PTR_FUN_004bb2d8);
            FUN_00360494(&DAT_005711e0);
        }
    }
    GT_STORE_P(self->holder , (const void *)&DAT_005711e8);
}
