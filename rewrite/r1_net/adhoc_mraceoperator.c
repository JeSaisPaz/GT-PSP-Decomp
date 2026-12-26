/* GT PSP EBOOT 0x00020638 - Adhoc script registration for MRaceOperator. */
#include "r1_net.h"

/* Fills the class instance slot with the shared MRaceOperator script binding object. */
GtAdhocClass *adhoc_mraceoperator(void)
{
    GtAdhocClass *instance = r1_core_class_instance_0028e12c();
    GT_STORE_P(r1_net_adhoc_mraceoperator_slot_004deb34 , instance);
    return instance;
}
