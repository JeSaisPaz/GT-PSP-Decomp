/* GT PSP EBOOT 0x000252dc - Adhoc script registration for MOrganizer. */
#include "r1_raceui.h"

/* Fills the class instance slot with the shared MOrganizer script binding object. */
GtAdhocClass *adhoc_morganizer(void)
{
    GtAdhocClass *instance = r1_core_class_instance_0028e12c();
    GT_STORE_P(r1_raceui_adhoc_morganizer_slot_004deb54 , instance);
    return instance;
}
