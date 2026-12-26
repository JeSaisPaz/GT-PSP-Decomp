/* GT PSP EBOOT 0x0042a514 - leaf helper */
#include "r8u_t31.h"
#include "../include/gt_div.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_0042a514(u32 *object, u32 *object2, u32 *object3)
{
  GenFrame_0042a514 frame;
  s32 word;
  s32 state;
  u32 *handle;
  u32 *handle2;
  s32 offset;
  u32 *handle3;
  s32 offset2;
  s32 state2;
  u32 *handle4;
  if ((R8U_A(object) != R8U_A(object2)) && (R8U_A(object3) != R8U_A(object2)))
  {
    frame.f_44 = (((s32) R8U_A(object2)) - ((s32) R8U_A(object))) >> 2;
    offset = (((s32) R8U_A(object3)) - ((s32) R8U_A(object))) >> 2;
    frame.f_48 = offset - frame.f_44;
    if (frame.f_44 == frame.f_48)
    {
      gen_callee_0042a14c(object, object2, object2);
    }
    else
    {
      state = gen_callee_003f4bd4(offset, frame.f_44);
      word = frame.f_44;
      offset = frame.f_48;
      if (0 < state)
      {
        frame.f_4c = 0;
        GT_STORE_P(frame.f_50 , R8U_P(R8U_A((void *) object3) + ((-frame.f_44) * 4)));
        frame.f_40 = (u32) (frame.f_44 < frame.f_48);
        handle4 = R8U_P(R8U_A((void *) object) + (frame.f_48 * 4));
        do
        {
          gen_callee_00272abc(frame.f_60, object);
          handle = object;
          if (frame.f_40 == 0)
          {
            state2 = gt_sdiv(frame.f_44, state) + (-1);
            offset2 = 0;
            handle2 = object;
            if (0 < state2)
            {
              do
              {
                offset2 = offset2 + 1;
                handle = R8U_P(R8U_A((void *) handle2) + (word * 4));
                if (R8U_A(handle2) < R8U_A(GT_LOAD_P(void, frame.f_50)))
                {
                  if (R8U_A(handle2) != R8U_A(handle))
                  {
                    gen_callee_00257ad8(handle2, *handle);
                  }
                  handle2 = handle;
                }
                handle = R8U_P(R8U_A((void *) handle2) + ((-offset) * 4));
                if (R8U_A(handle2) != R8U_A(handle))
                {
                  gen_callee_00257ad8(handle2, *handle);
                }
                handle2 = handle;
              }
              while (state2 != offset2);
            }
          }
          else
          {
            state2 = gt_sdiv(frame.f_48, state);
            offset2 = 0;
            if (0 < state2)
            {
              do
              {
                offset2 = offset2 + 1;
                handle3 = R8U_P(R8U_A((void *) handle) + ((-offset) * 4));
                handle2 = handle;
                if (R8U_A(handle4) < R8U_A(handle))
                {
                  if (R8U_A(handle3) != R8U_A(handle))
                  {
                    gen_callee_00257ad8(handle, *handle3);
                  }
                  handle2 = handle3;
                }
                handle = R8U_P(R8U_A((void *) handle2) + (word * 4));
                if (R8U_A(handle) != R8U_A(handle2))
                {
                  gen_callee_00257ad8(handle2, *handle);
                }
              }
              while (offset2 != state2);
            }
          }
          if (R8U_A(handle) != R8U_A(frame.f_60))
          {
            gen_callee2_00257ad8(handle, R8U_P(frame.f_60[0]));
          }
          object = R8U_P(R8U_A((void *) object) + 4);
          frame.f_4c = frame.f_4c + 1;
          gen_callee_002579ec(frame.f_60);
          handle4 = R8U_P(R8U_A((void *) handle4) + 4);
        }
        while (state != frame.f_4c);
      }
    }
  }
  return;
}
