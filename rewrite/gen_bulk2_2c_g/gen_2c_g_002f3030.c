/* GT PSP EBOOT 0x002f3030 - leaf helper */
#include "gen_bulk2_2c_g.h"

void gen_2c_g_002f3030(GenObj_2c_g_arg0_7be827 *value, u32 value2)
{
  u32 state;
  s32 offset;
  s32 offset2;
  state = (u32) value->f_34;
  if (state != 0)
  {
    offset2 = 0;
    offset = 0;
    do
    {
      if ((((s32) value2) < 0) || (value2 == (*((u8 *) (GT_LOAD_P(void, value->f_38) + offset)))))
      {
        gen_callee_002f2fe0(GT_LOAD_P(void, value->f_38) + offset);
        state = (u32) value->f_34;
      }
      offset2 = offset2 + 1;
      offset = offset + 0x1c;
    }
    while (offset2 < ((s32) state));
  }
  return;
}
