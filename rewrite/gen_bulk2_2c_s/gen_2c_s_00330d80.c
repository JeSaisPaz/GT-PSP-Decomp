/* GT PSP EBOOT 0x00330d80 - leaf helper */
#include "gen_bulk2_2c_s.h"

void gen_2c_s_00330d80(GenObj_2c_s_arg0_31e67e *object)
{
  s32 offset;
  offset = object->f_0;
  object->f_0 = offset + (-1);
  if ((offset + (-1)) == 0)
  {
    gen_callee_004768a8(object->f_4);
    return;
  }
  return;
}
