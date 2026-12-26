/* GT PSP EBOOT 0x000937e4 - compare two CarDriverParameter handle records */
#include "gtparams.h"

u32 car_driver_parameter_data_equal(const CarDriverParameterHandle *a,
                                    const CarDriverParameterHandle *b)
{
    const CarDriverParameterData *da = GT_LOAD_P(CarDriverParameterData, a->data);
    const CarDriverParameterData *db = GT_LOAD_P(CarDriverParameterData, b->data);
    u32 ta;
    u32 tb;

    if (gt_guest_memcmp(da, db, 0x8Cu) != 0)
        return 0;
    if (gt_guest_memcmp(&da->state, &db->state, 0x10u) != 0)
        return 0;
    ta = car_parameter_bswap32(da->type);
    tb = car_parameter_bswap32(db->type);
    if (ta != tb)
        return 0;
    if (!(ta == 0 && da->driver_number != 0)) {
        if (gt_guest_memcmp(&da->player_number, &db->player_number, 0x10u) != 0)
            return 0;
    }
    if (da->special_near != db->special_near)
        return 0;
    if (da->special_driver_model_identity != db->special_driver_model_identity)
        return 0;
    return 1;
}
