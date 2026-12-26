/* GT PSP EBOOT 0x000405fc - Adhoc script registration for MGadgetCondition. */
#include "r1_raceui.h"

/* Fills the class instance slot with the shared MGadgetCondition script binding object. */
GtAdhocClass *adhoc_mgadgetcondition(void)
{
    GtAdhocClass *instance = r1_core_class_instance_0028e12c();
    GT_STORE_P(r1_raceui_adhoc_mgadgetcondition_slot_004dec70 , instance);
    return instance;
}
