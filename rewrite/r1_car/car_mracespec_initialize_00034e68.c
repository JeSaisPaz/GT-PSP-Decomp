/* GT PSP EBOOT 0x00034e68 - car_mracespec_initialize_00034e68. */
#include "r1_car.h"

u64 car_mracespec_initialize_00034e68(MRaceSpecInit *self, u32 a1, u32 a2, u32 a3)
{
    return car_target_00034e4c(GT_LOAD_P(GtObjectPrefix, self->member_14), a1, a2, a3);
}
