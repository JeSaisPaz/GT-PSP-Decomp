/* GT PSP EBOOT 0x001e8318 - visit a property descriptor on the visitor. */
#include "r4_prop.h"

void r4_visit_property_001e8318(void *self, void *visitor, void *a2, void *a3, float fvalue5)
{
  (void) fvalue5;
    (void)a2;
    (void)a3;
    r4p_visit_property_t(self, visitor, r4_data_004c99f0, 0x0000014cu);
}
