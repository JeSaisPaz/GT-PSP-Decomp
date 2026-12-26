/* GT PSP EBOOT 0x0024b73c - leaf helper */
#include "r4u_props.h"

s32 r4u_props_0024b73c(R4uObj_0024b73c_value *value, R4uObj_0024b73c_value2 *value2)
{
  return value->f_c + (((u32) value2->f_2) * 8);
}
