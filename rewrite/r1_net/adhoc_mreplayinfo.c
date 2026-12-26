/* GT PSP EBOOT 0x0003d744 - Adhoc script registration for MReplayInfo. */
#include "r1_net.h"

/* Fills the class instance slot with the shared MReplayInfo script binding object. */
GtAdhocClass *adhoc_mreplayinfo(void)
{
    GtAdhocClass *instance = r1_core_class_instance_0028e12c();
    GT_STORE_P(r1_net_adhoc_mreplayinfo_slot_004dec38 , instance);
    return instance;
}
