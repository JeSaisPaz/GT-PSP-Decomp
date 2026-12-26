/* GT PSP EBOOT 0x00006500 - Adhoc script registration for MRenderControlFace. */
#include "r1_render.h"

/* Fills the class instance slot with the shared MRenderControlFace script binding object. */
GtAdhocClass *adhoc_mrendercontrolface(void)
{
    GtAdhocClass *instance = r1_core_class_instance_0028e12c();
    GT_STORE_P(r1_render_adhoc_mrendercontrolface_slot_004de95c , instance);
    return instance;
}
