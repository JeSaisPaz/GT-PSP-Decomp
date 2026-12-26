/* GT PSP EBOOT 0x002de5bc - leaf helper */
#include "gen_bulk2_2c_d.h"

s32 gen_2c_d_002de5bc(u32 *object)
{
  s32 state;
  GenObj_2c_d_002de5bc_tmp2 *entry;
  u32 *cursor;
  s32 offset;
  offset = 0;
  gen_callee_002e7808();
  entry = 0;
  cursor = object;
  if ((-1) < (*((s32 *) (GT_LOAD_P(void, gen_ptr_0053c67c) + 8))))
  {
    entry = GT_LOAD_P(void, gen_ptr_0053c67c);
  }
  while (entry != 0)
  {
    state = gen_callee4_002d9cd4(entry->f_8_u32, 0);
    if (state == 0)
    {
      entry = GT_LOAD_P(GenObj_2c_d_002de5bc_tmp2, entry->f_4);
    }
    else
    {
      offset = offset + 1;
      if (object != 0)
      {
        *cursor = entry->f_8_u32;
      }
      cursor = cursor + 1;
      entry = GT_LOAD_P(GenObj_2c_d_002de5bc_tmp2, entry->f_4);
    }
    if (entry->f_8 < 0)
    {
      entry = 0;
    }
  }

  gen_callee_002e782c();
  return offset;
}
