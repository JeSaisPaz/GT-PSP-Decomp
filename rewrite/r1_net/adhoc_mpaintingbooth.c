/* GT PSP EBOOT 0x00009638 - Adhoc script registration for MPaintingBooth. */
#include "r1_net.h"

/* Fills the class instance slot with the shared MPaintingBooth script binding object. */
GtAdhocClass *adhoc_mpaintingbooth(void)
{
    GtAdhocClass *instance = r1_core_class_instance_0028e12c();
    GT_STORE_P(r1_net_adhoc_mpaintingbooth_slot_004de9cc , instance);
    return instance;
}
