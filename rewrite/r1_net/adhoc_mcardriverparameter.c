/* GT PSP EBOOT 0x000493a0 - Adhoc script registration for MCarDriverParameter. */
#include "r1_net.h"

/* Fills the class instance slot with the shared MCarDriverParameter script binding object. */
GtAdhocClass *adhoc_mcardriverparameter(void)
{
    GtAdhocClass *instance = r1_core_class_instance_0028e12c();
    GT_STORE_P(r1_net_adhoc_mcardriverparameter_slot_004dece0 , instance);
    return instance;
}
