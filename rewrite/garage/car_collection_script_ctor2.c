/* GT PSP EBOOT 0x00018be8 - construct an MCarCollection script wrapper object (variant). */
#include "gtgarage.h"

extern void FUN_00272acc(void *obj);
extern u8 DAT_00571128;
extern GT_PTR32(void) DAT_00571130;
extern char PTR_FUN_004ba560[];
extern char PTR_FUN_004ba450[];
extern s32 FUN_0036041c(u8 *guard);
extern void FUN_00360494(u8 *guard);

void car_collection_script_ctor2(GtScriptObject *self)
{
    GtCarCollectionData *data;
    s32 i;
    s32 init;

    FUN_00272acc(self);
    GT_STORE_P(self->vtbl , (const void *)PTR_FUN_004ba450);
    data = (GtCarCollectionData *)gt_guest_alloc(0x448);
    GT_STORE_P(data->records , 0);
    for (i = 0; i < 30; ++i)
        car_parameter_handle_new(&data->favorites[i], 0);
    gt_guest_memset(data, 0, 0x30);
    GT_STORE_P(self->engine , data);
#if !GT_GUEST_LAYOUT
    gt_native_garage(2, data, 0, 0, 0, 0); /* the memory may have held another collection */
#endif
    if (DAT_00571128 == 0) {
        init = FUN_0036041c(&DAT_00571128);
        if (init != 0) {
            GT_STORE_P(DAT_00571130, (void *)PTR_FUN_004ba560);
            FUN_00360494(&DAT_00571128);
        }
    }
    GT_STORE_P(self->holder , (const void *)&DAT_00571130);
}
