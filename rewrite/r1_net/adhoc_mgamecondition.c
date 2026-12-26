/* GT PSP EBOOT 0x00041760 - Adhoc script registration for MGameCondition. */
#include "r1_net.h"

/* Fills the class instance slot with the shared MGameCondition script binding object. */
GtAdhocClass *adhoc_mgamecondition(void)
{
    GtAdhocClass *instance = r1_core_class_instance_0028e12c();
    GT_STORE_P(r1_net_adhoc_mgamecondition_slot_004dec8c , instance);
    return instance;
}
