/* GT PSP EBOOT 0x00033400 - Adhoc script registration for MController. */
#include "r1_input.h"

/* Fills the class instance slot with the shared MController script binding object. */
GtAdhocClass *adhoc_mcontroller(void)
{
    GtAdhocClass *instance = r1_core_class_instance_0028e12c();
    GT_STORE_P(r1_input_adhoc_mcontroller_slot_004debf8 , instance);
    return instance;
}
