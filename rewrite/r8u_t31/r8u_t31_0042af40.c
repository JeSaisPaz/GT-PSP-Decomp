/* GT PSP EBOOT 0x0042af40 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_0042af40(void *value, void *value2, s32 value3, GenObj_t31_arg3_5b3581 *object4)
{
  GenFrame_0042af40 frame;
  void *handle;
  s32 state;
  void *handle2;
  void *handle3;
  void *handle4;
  s32 offset;
  s32 offset2;
  handle = R8U_P(((s32) (((void *) value2) - ((void *) value))) >> 2);
  if (0x10 < R8U_A(handle))
  {
    offset2 = 0;
    GT_STORE_P(frame.f_40 , value);
    if (value3 != 0)
    {
      (void) state;
      handle4 = value2;
      offset = value3;
      do
      {
        handle3 = R8U_P(R8U_A((void *) value) + ((R8U_A(handle) / 2) * 4));
        state = GT_LOAD_FN(GenVfn_0042af40_1, GT_LOAD_P(GenVt_0042af40_object4, object4->f_0)->f_8)(object4, value, handle3);
        handle2 = R8U_P(R8U_A((void *) handle4) + (-4));
        offset = offset + (-1);
        handle = value;
        if (state == 0)
        {
          state = GT_LOAD_FN(GenVfn_0042af40_1, GT_LOAD_P(GenVt_0042af40_object4, object4->f_0)->f_8)(object4, value, handle2);
          if (state == 0)
          {
            handle = R8U_P(GT_LOAD_FN(GenVfn_0042af40_1, GT_LOAD_P(GenVt_0042af40_object4, object4->f_0)->f_8)(object4, handle3, handle2));
            if (handle == 0)
              goto label_1;
            handle = handle2;
          }
          label_2:
          ;

        }
        else
        {
          state = GT_LOAD_FN(GenVfn_0042af40_1, GT_LOAD_P(GenVt_0042af40_object4, object4->f_0)->f_8)(object4, handle3, handle2);
          if (state != 0)
          {
            label_1:
            handle = handle3;

            goto label_2;
          }
          state = GT_LOAD_FN(GenVfn_0042af40_1, GT_LOAD_P(GenVt_0042af40_object4, object4->f_0)->f_8)(object4, value, handle2);
          if (state != 0)
          {
            handle = handle2;
            goto label_2;
          }
        }
        gen_callee3_00272abc(frame.f_50, handle);
        value2 = gen_callee_0042a994(value, handle4, frame.f_50, object4);
        gen_callee_002579ec(frame.f_50);
        r8u_t31_0042af40(value2, handle4, offset, object4);
        offset2 = offset2 + 1;
        handle = R8U_P((((void *) value2) - GT_LOAD_P(void, frame.f_40)) >> 2);
        if (R8U_A(handle) < 0x11)
        {
          return;
        }
        if (value3 == offset2)
          break;
        (void) state;
        handle4 = value2;
      }
      while (1);
    }
    gen_callee_0042adc4(value, value2, value2, object4);
  }
  return;
}
