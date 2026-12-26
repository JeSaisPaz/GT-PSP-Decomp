/* GT PSP EBOOT 0x0024b750 - leaf helper */
#include "r4u_props.h"

s32 r4u_props_0024b750(R4uObj_0024b750_value *value, R4uObj_0024b750_value2 *value2)
{
  return value->f_8 + (((u32) value2->f_2) * ((u32) value->f_12));
}
