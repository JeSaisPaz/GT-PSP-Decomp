/* GT PSP EBOOT 0x000a38d4 - allocate a handle and copy CarParameter data from another handle. */
#include "gtgarage.h"

u32 car_parameter_handle_new_from_b(GtCarParameterHandle *dst,
                                     const GtCarParameterHandle *src, u32 flag_word)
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
    GT_STORE_P(dst->data , data);
    if (DAT_00571f28 == 0 && FUN_0036041c(&DAT_00571f28) != 0) {
        GT_STORE_P(DAT_00571f30.vtbl , PTR_FUN_004bec00);
        FUN_00360494(&DAT_00571f28);
    }
    GT_STORE_P(dst->owner , &DAT_00571f30);
    return car_parameter_data_copy(GT_LOAD_P(CarParameterData, dst->data), GT_LOAD_P(CarParameterData, src->data));
}
