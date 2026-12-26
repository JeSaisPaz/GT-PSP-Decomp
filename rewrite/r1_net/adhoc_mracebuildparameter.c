/* GT PSP EBOOT 0x0003f3cc - Adhoc script registration for MRaceBuildParameter. */
#include "r1_net.h"

/* Fills the class instance slot with the shared MRaceBuildParameter script binding object. */
GtAdhocClass *adhoc_mracebuildparameter(void)
{
    GtAdhocClass *instance = r1_core_class_instance_0028e12c();
    GT_STORE_P(r1_net_adhoc_mracebuildparameter_slot_004dec54 , instance);
    return instance;
}
