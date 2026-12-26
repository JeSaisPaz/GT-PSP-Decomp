/* GT PSP EBOOT 0x002e21c4 - leaf helper */
#include "g2m_b11.h"
void gen_g2m_b11_002e21c4(u32 value, Arg1Object_8ddfbb *value2, s32 value3)
{
  s8 state;
  s32 status;
  state = value2->s8_55;
  while (((state == '\0') && (value2->s32_4c < 1)) && ((status = FUN_002d6b0c((s32) value2->s16_1c), 0 < status)))
  {
    status = fn_sgxseq_002e1d60(value, value2, 0);
    if (status == 0)
    {
      return;
    }
    state = value2->s8_55;
  }

  status = fn_str_isfinished_002d6eec((s32) value2->s16_1c);
  if (status == 0)
  {
    if (0 < value2->s32_4c)
    {
      value2->s32_4c = value2->s32_4c - value3;
    }
  }
  else
  {
    value2->u8_55 = 1;
  }
  return;
}
