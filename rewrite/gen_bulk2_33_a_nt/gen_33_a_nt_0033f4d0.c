/* GT PSP EBOOT 0x0033f4d0 - leaf helper */
#include "gen_bulk2_33_a_nt.h"

void gen_33_a_nt_0033f4d0(void *value, u32 value2, u32 value3, GenObj_33_a_nt_arg3_a71da9 *value4, s32 value5)
{
  u16 state;
  (void) value2;
  (void) value3;
  if (value5 == 0xc)
  {
    state = value4->f_8_u16;
    if (state < 0x20)
    {
      if (((-1) < value4->f_a) && ((*((s16 *) (((void *) (((void *) value) + (((u32) state) * 2))) + 0x948))) == 0))
      {
        gen_callee3_0033cb48(value, (s32) ((s16) state), *((s16 *) (((void *) value4) + 0xa)));
        gen_callee_0033f370(value, (s32) value4->f_8, (s32) value4->f_a);
        return;
      }
    }
  }
  return;
}
