/* GT PSP EBOOT 0x001ce7a8 - leaf helper */
#include "gen_c2r3_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_c2r3_sample_001ce7a8(GenObj_c2r3_sample_arg0_33a734 *value, u32 value2)
{
  s32 offset;
  s32 state;
  s32 state2;
  gen_callee_001fcab0(value, value2);
  offset = gen_callee_00164c38(value);
  if (offset == 0)
  {
    return;
  }
  gen_callee_003304e0(gen_arru8_004f1134);
  offset = gen_callee_001ca170(value, value->f_198_u32);
  if ((-1) < offset)
  {
    gen_callee_001cd908(value, value2);
    offset = value->f_1b0;
    if (offset <= value->f_1b4)
    {
      do
      {
        state = gen_callee_001ca23c(value, offset);
        if ((state != 0) && ((value->f_154 == 0) || (state != value->f_154)))
        {
          gen_callee_001fc9cc(value, value2, state);
        }
        state2 = gen_callee_00165330(value);
        if (state2 == 0)
        {
          state = value->f_1b4;
        }
        else
          if (offset == value->f_198)
        {
          if (value->f_1c0 == 0)
          {
            value->f_1c0_u32 = 0;
          }
          else
            if ((value->f_e0 & 0x1000000) == 0)
          {
            if (value->f_188 != 0)
            {
              state = value->f_188;
            }
            if (state == 0)
            {
              value->f_1c0_u32 = 0;
            }
            else
            {
              state2 = gen_callee_00164c84(state);
              if (state2 == 0)
              {
                value->f_1c0_u32 = 0;
              }
              else
              {
                gen_callee_001abf3c(value2, state);
                value->f_1c0_u32 = 0;
              }
            }
          }
          else
          {
            value->f_1c0_u32 = 0;
          }
          state = value->f_1b4;
        }
        else
        {
          state = value->f_1b4;
        }
        offset = offset + 1;
      }
      while (offset <= state);
    }
  }
  gen_callee_0033057c(gen_arru8_004f1134);
  return;
}
