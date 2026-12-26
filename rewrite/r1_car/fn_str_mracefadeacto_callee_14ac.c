/* GT PSP EBOOT 0x000314ac - register the race-fade tag on the object and cast it onto the target. */
#include "r1_car.h"

extern const u8 r1_ref_004f2ed8[];
extern void car_insert_0020bd20(GtObjectPrefix *owner, const void *slot);
extern u32 car_cast_00031334(GtObjectPrefix *self, void *argument);

u32 fn_str_mracefadeacto_callee_14ac(GtObjectPrefix *self, void *argument)
{
    car_insert_0020bd20(self, r1_ref_004f2ed8);
    return car_cast_00031334(self, argument);
}
