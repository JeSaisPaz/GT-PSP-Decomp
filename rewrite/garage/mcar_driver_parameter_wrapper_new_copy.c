/* GT PSP EBOOT 0x0004b5bc - MCarDriverParameter wrapper constructor from a source handle (variant) */
#include "gtparams.h"

extern u8 DAT_005711d0;
extern GT_PTR32(void) DAT_005711d8;
extern char PTR_FUN_004b9018[];
extern char PTR_FUN_004badc8[];

void mcar_driver_parameter_wrapper_new_copy(GtScriptObject *self, const CarDriverParameterHandle *src)
{
    CarDriverParameterHandle *handle;
    s32 init;

    FUN_00272acc(self);
    GT_STORE_P(self->vtbl , (const void *)PTR_FUN_004b9018);
    handle = (CarDriverParameterHandle *)gt_guest_alloc(0x30);
    FUN_00093d9c(handle, src);
    GT_STORE_P(self->engine , handle);
    if (DAT_005711d0 == 0) {
        init = FUN_0036041c(&DAT_005711d0);
        if (init != 0) {
            GT_STORE_P(DAT_005711d8, (void *)PTR_FUN_004badc8);
            FUN_00360494(&DAT_005711d0);
        }
    }
    GT_STORE_P(self->holder , (const void *)&DAT_005711d8);
}
