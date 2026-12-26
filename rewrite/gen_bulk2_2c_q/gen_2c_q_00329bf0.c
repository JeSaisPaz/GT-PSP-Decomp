/* GT PSP EBOOT 0x00329bf0 - leaf helper */
#include "gen_bulk2_2c_q.h"

u32 gen_2c_q_00329bf0(s32 value)
{
  s32 state;
  u32 result;
  u32 result2;
  result = 0x14d;
  result2 = 0xa6;
  if (0x14d < value)
  {
    value = 0x14d;
    goto label_1;
  }
  if (value < 1)
  {
    value = 1;
  }
  else
  {
    result = 0x14d;
    result2 = 0xa6;
    if (0x10a < value)
      goto label_1;
    result = 0x10a;
    result2 = 0x85;
    if (0xde < value)
      goto label_1;
    result = 0xde;
    result2 = 0x6f;
    if (0xbe < value)
      goto label_1;
  }
  result = 0xbe;
  result2 = 0x5f;
  label_1:
  state = gen_callee_00476f70(result, value, result2);

  return (u8) (state == 0);
}
