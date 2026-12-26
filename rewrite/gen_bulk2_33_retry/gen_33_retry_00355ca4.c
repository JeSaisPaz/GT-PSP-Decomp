/* GT PSP EBOOT 0x00355ca4 - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_33_retry_00355ca4(GenObj_33_retry_arg0_7586bb *value, s32 value2)
{
  u32 word;
  s32 offset;
  u32 state;
  u32 state2;
  state = (u32) value->f_205;
  if (state == 0xff)
  {
    word = 0;
  }
  else
  {
    offset = state * 0x10;
    if (value2 != (*((s32 *) (((void *) (((void *) value) + offset)) + 0xc))))
    {
      do
      {
        state2 = (u32) (*((u8 *) (((void *) (((void *) value) + offset)) + 2)));
        offset = state2 * 0x10;
        if (state2 == 0xff)
        {
          return 0;
        }
      }
      while (value2 != (*((s32 *) (((void *) (((void *) value) + offset)) + 0xc))));
      if (state != state2)
      {
        gen_callee_4e3327_00355bc0(value, ((void *) value) + 0x204, state2);
        gen_callee_a7623e_00355b7c(value, ((void *) value) + 0x204, 3, state2);
      }
    }
    word = *((u32 *) (((void *) (((void *) value) + offset)) + 8));
  }
  return word;
}
