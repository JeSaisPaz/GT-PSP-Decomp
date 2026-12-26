/* GT PSP EBOOT 0x00042e18 - Adhoc script registration for MRaceParameter. */
#include "r1_net.h"

/* Fills the class instance slot with the shared MRaceParameter script binding object. */
GtAdhocClass *adhoc_mraceparameter(void)
{
    GtAdhocClass *instance = r1_core_class_instance_0028e12c();
    GT_STORE_P(r1_net_adhoc_mraceparameter_slot_004deca8 , instance);
    return instance;
}
