/* GT PSP EBOOT 0x0042cf28 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void fn_str_vector_m_fill_insert_0042cf28(GenObj_t31_arg0_eb4a4d *object, s32 value2, u32 value3, void *value4)
{
  GenFrame_0042cf28 frame;
  u32 *handle;
  void *handle2;
  void *handle3;
  void *cursor;
  void *handle4;
  void *handle5;
  frame.f_30[0] = value3;
  if (value3 != 0)
  {
    if (((u32) (((s32) (((void *) GT_LOAD_P(u8, object->f_8)) - ((void *) GT_LOAD_P(void, object->f_4)))) >> 2)) < value3)
    {
      handle4 = R8U_P(((s32) (((void *) GT_LOAD_P(void, object->f_4)) - ((void *) GT_LOAD_P(void, object->f_0)))) >> 2);
      frame.f_34 = R8U_A(handle4);
      if ((0x3fffffff - R8U_A(handle4)) < value3)
      {
        gen_callee3_00356ddc(gen_str_004aef1c);
      }
      handle = frame.f_30;
      if (value3 <= R8U_A(handle4))
      {
        handle = &frame.f_34;
      }
      handle5 = R8U_P(-4);
      if (R8U_A(handle4) <= (R8U_A(handle4) + (*handle)))
      {
        handle5 = R8U_P((R8U_A(handle4) + (*handle)) * 4);
      }
      handle2 = gen_callee_00257c20(handle5, 4);
      handle3 = gen_callee2_0042ca6c(GT_LOAD_P(void, object->f_0), value2, handle2, &frame.f_3c);
      gen_callee_0042cd44(handle3, R8U_P(frame.f_30[0]), value4, &frame.f_3d);
      handle3 = gen_callee3_0042ca6c(value2, GT_LOAD_P(void, object->f_4), R8U_P(R8U_A(handle3) + (frame.f_30[0] * 4)), &frame.f_3e);
      gen_callee_0042bbf8(GT_LOAD_P(void, object->f_0), GT_LOAD_P(void, object->f_4), &frame.f_3f);
      cursor = GT_LOAD_P(void, object->f_0);
      if (cursor != 0)
      {
        gen_callee_00257c54(cursor, ((((void *) GT_LOAD_P(u8, object->f_8)) - cursor) >> 2) << 2, 4);
      }
      GT_STORE_P(object->f_8 , R8U_P(R8U_A(handle2) + R8U_A(handle5)));
      GT_STORE_P(object->f_4 , handle3);
      GT_STORE_P(object->f_0 , handle2);
    }
    else
    {
      gen_callee3_00384f44(&frame.f_38, value4);
      handle5 = GT_LOAD_P(void, object->f_4);
      handle4 = R8U_P((R8U_A((void *) handle5) - value2) >> 2);
      if (frame.f_30[0] < R8U_A(handle4))
      {
        gen_callee_0042cdac(R8U_P(R8U_A((void *) handle5) + (frame.f_30[0] * (-4))), handle5, handle5, &frame.f_39);
        handle2 = R8U_P(R8U_A((void *) handle5) + (frame.f_30[0] * (-4)));
        handle3 = R8U_P((R8U_A((void *) handle2) - value2) >> 2);
        GT_STORE_P(object->f_4 , R8U_P(R8U_A((void *) GT_LOAD_P(void, object->f_4)) + (frame.f_30[0] * 4)));
        if (0 < R8U_A(handle3))
        {
          cursor = 0;
          do
          {
            handle5 = R8U_P(R8U_A((void *) handle5) + (-4));
            handle2 = R8U_P(R8U_A((void *) handle2) + (-4));
            cursor = R8U_P(R8U_A(cursor) + 1);
            gen_callee_003815e0(handle5, handle2);
          }
          while (R8U_A(cursor) != R8U_A(handle3));
        }
        gen_callee_0042ced8(value2, value2 + (frame.f_30[0] * 4), &frame.f_38);
      }
      else
      {
        gen_callee_0042ce0c(handle5, R8U_P(frame.f_30[0] - R8U_A(handle4)), &frame.f_38, &frame.f_3a);
        handle2 = R8U_P(R8U_A((void *) GT_LOAD_P(void, object->f_4)) + ((frame.f_30[0] - R8U_A(handle4)) * 4));
        GT_STORE_P(object->f_4 , handle2);
        gen_callee_0042ce74(value2, handle5, handle2, &frame.f_3b);
        GT_STORE_P(object->f_4 , R8U_P(R8U_A((void *) GT_LOAD_P(void, object->f_4)) + (R8U_A(handle4) * 4)));
        gen_callee2_0042ced8(value2, handle5, &frame.f_38);
      }
      if ((R8U_A((void *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_38)) + (-0xc)))) != R8U_A(gen_arru8_00570fd0)) && ((handle5 = gen_callee2_0035c804(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_38)) + (-4)), 0xffffffff), R8U_A(handle5) < 1)))
      {
        gen_callee_0038142c((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_38)) + (-0xc))), &frame.f_40);
      }
    }
  }
  return;
}
