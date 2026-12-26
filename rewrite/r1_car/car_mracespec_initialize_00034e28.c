/* GT PSP EBOOT 0x00034e28 - car_mracespec_initialize_00034e28. */
#include "r1_car.h"

u64 car_mracespec_initialize_00034e28(MRaceSpecInit *self, u32 a1, u32 a2, u32 a3)
{
    return car_target_00034da8(GT_LOAD_P(GtObjectPrefix, self->member_14), a1, a2, a3);
}
