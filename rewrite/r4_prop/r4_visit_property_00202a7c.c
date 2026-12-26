/* GT PSP EBOOT 0x00202a7c - visit a property descriptor on the visitor. */
#include "r4_prop.h"

void r4_visit_property_00202a7c(void *self, void *visitor, void *a2, void *a3, float fvalue5)
{
  (void) fvalue5;
    (void)a2;
    (void)a3;
    r4p_visit_property_t(self, visitor, r4_data_004ca190, 0x00000020u);
}
