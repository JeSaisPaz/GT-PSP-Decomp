/* GT PSP EBOOT 0x00006a1c - Adhoc script registration for MSpectatorDisplayFace. */
#include "r1_render.h"

/* Fills the class instance slot with the shared MSpectatorDisplayFace script binding object. */
GtAdhocClass *adhoc_mspectatordisplayface(void)
{
    GtAdhocClass *instance = r1_core_class_instance_0028e12c();
    GT_STORE_P(r1_render_adhoc_mspectatordisplayface_slot_004de978 , instance);
    return instance;
}
