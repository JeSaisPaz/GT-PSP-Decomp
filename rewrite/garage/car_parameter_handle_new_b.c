/* GT PSP EBOOT 0x000a3a74 - duplicate default CarParameter handle constructor. */
#include "gtgarage.h"

void car_parameter_handle_new_b(GtCarParameterHandle *h, u32 flag_word)
{
    u8 flag = (u8) flag_word;
    GtCarParameterData *data;

    if (flag == 0) {
        data = (GtCarParameterData *)gt_guest_alloc(0x4d8u);
        car_parameter_data_construct(data);
    } else {
        data = (GtCarParameterData *)gt_guest_new_array(0x4d8u);
        car_parameter_data_construct_b(data);
        GT_STORE_P(data->vtbl , (const void *)PTR_FUN_004bebe8);
    }
    GT_STORE_P(h->data , data);
    if (DAT_00571f28 == 0 && FUN_0036041c(&DAT_00571f28) != 0) {
        GT_STORE_P(DAT_00571f30.vtbl , PTR_FUN_004bec00);
        FUN_00360494(&DAT_00571f28);
    }
    GT_STORE_P(h->owner , &DAT_00571f30);
    FUN_000a319c(h);
}
