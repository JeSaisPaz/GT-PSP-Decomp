/* GT PSP EBOOT 0x0032050c - leaf helper */
#include "gen_bulk2_2c_p.h"

u32 gen_2c_p_0032050c(GenObj_2c_p_arg0_79a16f *value)
{
  s8 state;
  u8 word;
  u32 word2;
  gen_callee_003304e0(((u8 *) value) + 0x1c);
  state = value->f_9c;
  word = 0;
  if (state == '\0')
  {
    word = value->f_c == 0;
  }
  gen_callee_0033057c(((void *) value) + 0x1c);
  if (word)
  {
    gen_callee_00324c44(((void *) value) + 0x44);
  }
  word2 = 0xffffffff;
  if (state == '\0')
  {
    word2 = 0;
  }
  return word2;
}
