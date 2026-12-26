/* GT PSP EBOOT 0x00009b54 - Adhoc script registration for MRaceDisplayFace. */
#include "r1_render.h"

/* Fills the class instance slot with the shared MRaceDisplayFace script binding object. */
GtAdhocClass *adhoc_mracedisplayface(void)
{
    GtAdhocClass *instance = r1_core_class_instance_0028e12c();
    GT_STORE_P(r1_render_adhoc_mracedisplayface_slot_004de9e8 , instance);
    return instance;
}
