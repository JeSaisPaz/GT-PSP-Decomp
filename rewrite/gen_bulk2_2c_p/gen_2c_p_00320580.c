/* GT PSP EBOOT 0x00320580 - leaf helper */
#include "gen_bulk2_2c_p.h"

u32 gen_2c_p_00320580(GenObj_2c_p_arg0_7af63d *value)
{
  s8 state;
  u8 word;
  u32 word2;
  gen_callee_003304e0(((u8 *) value) + 0x1c);
  state = value->f_9c;
  word = 0;
  if (state == '\0')
  {
    word = value->f_18 == value->f_c;
  }
  gen_callee_0033057c(((void *) value) + 0x1c);
  if (word)
  {
    gen_callee_00324c44(((void *) value) + 0x70);
  }
  word2 = 0xffffffff;
  if (state == '\0')
  {
    word2 = 0;
  }
  return word2;
}
