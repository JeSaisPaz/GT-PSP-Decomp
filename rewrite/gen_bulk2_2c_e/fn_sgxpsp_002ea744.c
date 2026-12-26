/* GT PSP EBOOT 0x002ea744 - leaf helper */
#include "gen_bulk2_2c_e.h"

void fn_sgxpsp_002ea744(u32 value, s32 *object2, s32 *object3, s32 *object4)
{
  s32 state;
  s32 state2;
  *object2 = -1;
  *object3 = 0;
  state = *object4;
  while (1)
  {
    if ((state != 0) || ((state = gen_callee_002ea5a0(value), (state != 0) && ((state = gen_callee_002ea608(), state == 0)))))
    {
      return;
    }
    state = sceIoOpen(value, gen_data_0053e004 | 1, 0);
    if ((-1) < state)
    {
      state2 = (u32) sceIoLseek(state, ((u64) (u32) (0) << 32) | (u32) (0), 2);
      *object3 = state2;
      if (state2 < 0)
      {
        sceIoClose(state);
        state = *object3;
      }
      else
      {
        state2 = (u32) sceIoLseek(state, ((u64) (u32) (0) << 32) | (u32) (0), 0);
        if (state2 < 0)
        {
          sceIoClose(state);
          state = state2;
        }
      }
    }
    *object2 = state;
    if ((-1) < state)
      break;
    if ((gen_data_004dbb3c & 1) != 0)
    {
      gen_callee3_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048df50, 0xbfe, gen_str_0048e4e4, value);
    }
    gen_callee_002ea6e0(object4);
    state = *object4;
  }

  return;
}
