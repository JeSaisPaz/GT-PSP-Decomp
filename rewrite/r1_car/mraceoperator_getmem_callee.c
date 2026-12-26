/* GT PSP EBOOT 0x00020774 - report the stored race-operator pointer into the object and return it. */
#include "r1_car.h"

extern GT_PTR32(const void) const car_global_004deb3c;
extern void car_report_0024f224(GtObjectPrefix *owner, const void *slot);

void *mraceoperator_getmem_callee(GtObjectPrefix *self)
{
    R1CarReportSlot slot;

    GT_STORE_P(slot.value , GT_LOAD_P(const void, car_global_004deb3c));
    car_report_0024f224(self, &slot);
    return self;
}
