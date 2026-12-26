/* GT PSP EBOOT 0x00257a28 - leaf helper */
#include "r4u_rest.h"

void r4u_rest_00257a28(R4uObj_00257a28_value *value)
{
  s32 offset;
  offset = value->f_4;
  value->f_4 = offset + 1;
  if (offset == 0)
  {
    r4u_callee_00257a08(value);
    return;
  }
  return;
}
