/* GT PSP EBOOT 0x002d7d58 - leaf helper */
#include "gen_bulk2_2c_c.h"

s32 fn_str_getbankptr_002d7d58(u32 value)
{
  s32 offset;
  s32 word;
  offset = gen_callee2_002d7278(value, gen_str_0048ce58);
  word = offset + 0x19c;
  if (offset == 0)
  {
    word = 0;
  }
  return word;
}
