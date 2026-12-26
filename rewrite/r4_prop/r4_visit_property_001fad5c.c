/* GT PSP EBOOT 0x001fad5c - visit a property descriptor on the visitor. */
#include "r4_prop.h"

void r4_visit_property_001fad5c(void *self, void *visitor, void *a2, void *a3, float fvalue5)
{
  (void) fvalue5;
    (void)a2;
    (void)a3;
    r4p_visit_property_t(self, visitor, r4_data_004c99c0, 0x00000124u);
}
