/* GT PSP EBOOT 0x000c3474 - leaf helper */
#include "r2_rem_ops.h"

u32 r2_rem_000c3474_op(u32 value, GenObj_rem_arg1_cd705d *object2, GenObj_rem_arg2_fd7ae2 *object3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9)
{
  GenFrame_000c3474 frame = {0};
  s32 state;
  u32 state2;
  u32 word;
  if (object2 == 0)
  {
    word = 0;
  }
  else
  {
    state = GT_LOAD_FN(GenVfn_000c3474_1, GT_LOAD_P(GenVt_000c3474_object2, object2->f_0)->f_8)(object2, object2, object3, gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9);
    if (state == 0)
    {
      word = 0;
    }
    else
    {
      state2 = object3->f_0;
      if (state2 == 0)
      {
        word = 0;
      }
      else
      {
        if ((state2 & 0x20) != 0)
        {
          object3->f_50 = 1;
        }
        if ((state2 & 0x10) != 0)
        {
          GT_STORE_P(object3->f_4c , 0);
        }
        state = -1;
        if ((state2 & 0x17) != 0)
        {
          state2 = object3->f_4;
          if (state2 == 1)
          {
            state = gen_callee_000c311c(value, object2, object3);
            state2 = object3->f_0;
          }
          else
            if (state2 == 2)
          {
            state = gen_callee_000c286c(value, object2, object3);
            state2 = object3->f_0;
          }
          else
          {
            if (state2 != 0)
            {
              return 0;
            }
            state = gen_callee_000c2eb4(value, object2, object3);
            state2 = object3->f_0;
          }
        }
        word = 1;
        if (((state2 & 0x10) != 0) && ((GT_STORE_P(object3->f_4c , 0), (-1) < state)))
        {
          gen_callee_000c10b8(frame.f_30, object2, object3->f_8);
          GT_STORE_P(object3->f_4c , gen_callee3_000c10c4(frame.f_30, state));
          word = 1;
        }
      }
    }
  }
  return word;
}
