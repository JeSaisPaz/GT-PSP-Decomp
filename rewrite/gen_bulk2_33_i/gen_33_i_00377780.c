/* GT PSP EBOOT 0x00377780 - leaf helper */
#include "gen_bulk2_33_i.h"

s32 gen_33_i_00377780(GenObj_33_i_arg0_50f6bb *value, u32 value2, u32 value3)
{
  u16 word;
  void *handle;
  word = value->f_c;
  if ((word & 0x100) != 0)
  {
    handle = gen_callee_003756c4();
    gen_callee_0037c7fc(handle, (s32) value->f_e, 0, 2);
    word = value->f_c;
  }
  value->f_c = word & 0xefff;
  handle = gen_callee_003756c4();
  return gen_callee_0037c438(handle, (s32) value->f_e, value2, value3);
}
