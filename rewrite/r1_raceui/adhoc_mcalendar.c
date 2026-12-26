/* GT PSP EBOOT 0x00013a1c - Adhoc script registration for MCalendar. */
#include "r1_raceui.h"

/* Fills the class instance slot with the shared MCalendar script binding object. */
GtAdhocClass *adhoc_mcalendar(void)
{
    GtAdhocClass *instance = r1_core_class_instance_0028e12c();
    GT_STORE_P(r1_raceui_adhoc_mcalendar_slot_004dea94 , instance);
    return instance;
}
