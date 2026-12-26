/* GT PSP EBOOT 0x00048464 - Adhoc script registration for MCarThin. */
#include "r1_net.h"

/* Fills the class instance slot with the shared MCarThin script binding object. */
GtAdhocClass *adhoc_mcarthin(void)
{
    GtAdhocClass *instance = r1_core_class_instance_0028e12c();
    GT_STORE_P(r1_net_adhoc_mcarthin_slot_004decc4 , instance);
    return instance;
}
