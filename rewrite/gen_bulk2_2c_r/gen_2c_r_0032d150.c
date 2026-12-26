/* GT PSP EBOOT 0x0032d150 - leaf helper */
#include "gen_bulk2_2c_r.h"

void gen_2c_r_0032d150(GenObj_2c_r_arg0_9eb78d *value, GenObj_2c_r_arg1_112b77 *object2)
{
  GenFrame_0032d150 frame;
  s32 word;
  GenObj_2c_r_0032d150_ptr *entry;
  s32 offset;
  s32 state;
  word = object2->f_0;
  state = value->f_8f8;
  frame.f_1c = (u32) (*(u8 *) (void *) &object2->f_4);
  if (0 < state)
  {
    offset = 0;
    do
    {
      entry = gen_callee2_0032b948(value, offset);
      offset = offset + 1;
      if (((entry->f_4 != 0) && (entry->f_8 == ((u32) word))) && (entry->f_c == frame.f_1c))
      {
        gen_callee_0032d000(value, entry->f_0, 0, 0);
        state = value->f_8f8;
      }
    }
    while (offset < state);
  }
  return;
}
