/* GT PSP EBOOT 0x00330d40 - leaf helper */
#include "gen_bulk2_2c_s.h"

void gen_2c_s_00330d40(GenObj_2c_s_arg0_31e67e *object)
{
  s32 result;
  s32 offset;
  result = gen_callee_00476888();
  offset = object->f_0;
  object->f_0 = offset + 1;
  if ((offset + 1) == 1)
  {
    object->f_4 = result;
  }
  return;
}
