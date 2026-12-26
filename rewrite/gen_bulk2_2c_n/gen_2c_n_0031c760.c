/* GT PSP EBOOT 0x0031c760 - leaf helper */
#include "gen_bulk2_2c_n.h"

void gen_2c_n_0031c760(GenObj_2c_n_arg0_20387f *object)
{
  s32 state;
  s32 offset;
  offset = object->f_8;
  state = object->f_4;
  if (state == offset)
  {
    object->f_0 = offset;
    return;
  }
  if (object->f_0 < state)
  {
    object->f_0 = state;
    return;
  }
  if (offset <= object->f_0)
  {
    object->f_0 = offset + (-1);
  }
  return;
}
