/* GT PSP EBOOT 0x00034d70 - Adhoc script registration for MRaceSpec. */
#include "r1_net.h"

/* Fills the class instance slot with the shared MRaceSpec script binding object. */
GtAdhocClass *adhoc_mracespec(void)
{
    GtAdhocClass *instance = r1_core_class_instance_0028e12c();
    GT_STORE_P(r1_net_adhoc_mracespec_slot_004dec14 , instance);
    return instance;
}
