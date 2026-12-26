/* GT PSP EBOOT 0x0042b130 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

GenObj_t31_arg0_7ffe04 *r8u_t31_0042b130(GenObj_t31_arg0_7ffe04 *object, GenObj_t31_arg1_f56df3 *object2)
{
  GenFrame_0042b130 frame;
  u32 offset;
  s32 offset2;
  u32 *handle;
  s32 offset3;
  u32 *handle2;
  s32 offset4;
  u32 offset5;
  u32 state;
  if (R8U_A(object2) != R8U_A(object))
  {
    offset4 = object2->f_4;
    handle2 = GT_LOAD_P(void, object2->f_0);
    handle = (void *) GT_LOAD_P(void, object->f_0_ptr);
    state = (offset4 - ((s32) R8U_A(handle2))) >> 2;
    if (((u32) ((object->f_8 - ((s32) R8U_A(handle))) >> 2)) < state)
    {
      offset2 = state * 4;
      offset3 = gen_callee3_00257c20(offset2, 4);
      gen_callee_00429c4c(handle2, offset4, offset3, &frame.f_30);
      gen_callee_003816b0(object->f_0, object->f_4, frame.f_2d);
      offset4 = object->f_0;
      if (offset4 != 0)
      {
        gen_callee2_00257c54(offset4, ((object->f_8 - offset4) >> 2) << 2, 4);
      }
      object->f_8 = offset3 + offset2;
      object->f_0 = offset3;
    }
    else
    {
      offset3 = object->f_4;
      offset = (offset3 - ((s32) R8U_A(handle))) >> 2;
      if (offset < state)
      {
        if (0 < ((s32) offset))
        {
          offset5 = 0;
          do
          {
            offset5 = offset5 + 1;
            if (R8U_A(handle2) != R8U_A(handle))
            {
              gen_callee_00257ad8(handle, *handle2);
            }
            handle2 = R8U_P(R8U_A((void *) handle2) + 4);
            handle = R8U_P(R8U_A((void *) handle) + 4);
          }
          while (offset != offset5);
          handle2 = GT_LOAD_P(void, object2->f_0);
          offset4 = object2->f_4;
          handle = (void *) GT_LOAD_P(void, object->f_0_ptr);
          offset3 = object->f_4;
        }
        gen_callee2_00429c4c(((s32) R8U_A(handle2)) + ((offset3 - ((s32) R8U_A(handle))) & 0xfffffffcU), offset4, offset3, &frame.f_2f);
        offset2 = state << 2;
      }
      else
      {
        if (0 < ((s32) state))
        {
          offset = 0;
          do
          {
            offset = offset + 1;
            if (R8U_A(handle2) != R8U_A(handle))
            {
              gen_callee_00257ad8(handle, *handle2);
            }
            handle2 = R8U_P(R8U_A((void *) handle2) + 4);
            handle = R8U_P(R8U_A((void *) handle) + 4);
          }
          while (state != offset);
          offset3 = object->f_4;
        }
        gen_callee_00381754(handle, offset3, &frame.f_2e);
        offset2 = state << 2;
      }
    }
    object->f_4 = object->f_0 + offset2;
  }
  return object;
}
