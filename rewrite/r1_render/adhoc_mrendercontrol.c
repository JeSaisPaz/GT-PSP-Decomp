/* GT PSP EBOOT 0x00005af8 - Adhoc script registration for MRenderControl. */
#include "r1_render.h"

/* Fills the class instance slot with the shared MRenderControl script binding object. */
GtAdhocClass *adhoc_mrendercontrol(void)
{
    GtAdhocClass *instance = r1_core_class_instance_0028e12c();
    GT_STORE_P(r1_render_adhoc_mrendercontrol_slot_004de940 , instance);
    return instance;
}
