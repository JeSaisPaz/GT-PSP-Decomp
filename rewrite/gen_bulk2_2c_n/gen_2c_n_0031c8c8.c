/* GT PSP EBOOT 0x0031c8c8 - leaf helper */
#include "gen_bulk2_2c_n.h"

s32 gen_2c_n_0031c8c8(GenObj_2c_n_arg0_9266ff *value)
{
  s32 state;
  s32 offset;
  s32 *cursor;
  offset = 0;
  if (value->f_4 != 0)
  {
    cursor = ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) value))))))))))))) + 0xc;
    do
    {
      state = *cursor;
      offset = offset + 1;
      cursor = cursor + 2;
    }
    while (state != 0);
  }
  return offset;
}
