/* GT PSP EBOOT 0x00093d9c - initialise a driver handle and copy a source driver handle (variant) */
#include "gtparams.h"

extern u8 DAT_00571ee8;
extern CarDriverParameterOwner DAT_00571ef0;
extern CarDriverParameterOwnerVtbl PTR_FUN_004bdff0;

void car_driver_parameter_handle_init_from2(CarDriverParameterHandle *handle,
                                            const CarDriverParameterHandle *src)
{
    CarDriverParameterData *data;
    s32 init;
    u32 i;

    data = (CarDriverParameterData *)gt_guest_alloc(0xB8u);
    (void)FUN_00147f50(&data->state);
    gt_guest_memset(data, 0, 0x8Cu);
    FUN_00147efc(&data->state);
    data->type = 0xFFFFFFFFu;
    data->special_near = 0;
    data->player_number = 0;
    data->driver_number = 0;
    data->ai_second = 0;
    data->unk_0a9[0] = 0;
    data->unk_0a9[1] = 0;
    data->ai_first = 0;
    data->unk_0ac = 0;
    data->ai_grove_level = 0;
    data->unk_0ae = 0;
    data->ai_level = 0;
    data->special_driver_model_identity = 0;
    for (i = 0; i < 6; ++i)
        data->unk_0b2[i] = 0;
    GT_STORE_P(handle->data , data);
    if (DAT_00571ee8 == 0) {
        init = FUN_0036041c(&DAT_00571ee8);
        if (init != 0) {
            GT_STORE_P(DAT_00571ef0.vtbl , &PTR_FUN_004bdff0);
            FUN_00360494(&DAT_00571ee8);
        }
    }
    GT_STORE_P(handle->owner , &DAT_00571ef0);
    FUN_00092d94(&handle->profile);
    *GT_LOAD_P(CarDriverParameterData, handle->data) = *GT_LOAD_P(CarDriverParameterData, src->data);
    (void)FUN_00092e38(&handle->profile, &src->profile);
}
