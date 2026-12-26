/* GT PSP EBOOT 0x002499ec - leaf helper */
#include "r4u_io.h"

void r4u_io_002499ec(R4uObj_002499ec_value *value, u32 *object2, u32 *object3, void *value4)
{
  r4u_callee_0024979c(value, value4, 0, 0, 1);
  *object2 = value->f_34;
  *object3 = value->f_38;
  return;
}
