/* GT PSP EBOOT 0x00447b10 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void fn_str_vector_m_fill_insert_00447b10(GenObj_t31_arg0_074413 *object, void *value2, u32 value3, u32 *object4)
{
  GenFrame_00447b10 frame;
  u16 word;
  u32 *handle;
  void *handle2;
  u16 *cursor;
  void *handle3;
  void *handle4;
  u16 *cursor2;
  s32 offset;
  void *handle5;
  frame.f_30[0] = value3;
  if (value3 == 0)
  {
    return;
  }
  cursor2 = GT_LOAD_P(void, object->f_4);
  if (value3 <= ((u32) ((object->f_8 - ((s32) R8U_A(cursor2))) >> 2)))
  {
    handle3 = R8U_P((((s32) R8U_A(cursor2)) - ((s32) R8U_A((void *) value2))) >> 2);
    frame.f_38 = *object4;
    if (R8U_A(handle3) <= value3)
    {
      gen_callee_00446df0(cursor2, R8U_P(value3 - R8U_A(handle3)), &frame.f_38, &frame.f_3b);
      handle4 = R8U_P(R8U_A((void *) GT_LOAD_P(void, object->f_4)) + ((frame.f_30[0] - R8U_A(handle3)) * 4));
      GT_STORE_P(object->f_4 , handle4);
      gen_callee_00447040(value2, cursor2, handle4, &frame.f_3c);
      GT_STORE_P(object->f_4 , R8U_P(R8U_A((void *) GT_LOAD_P(void, object->f_4)) + (R8U_A(handle3) * 4)));
      gen_callee_00447014(value2, R8U_A(cursor2), &frame.f_38);
      return;
    }
    gen_callee_00446d60(R8U_P(R8U_A((void *) cursor2) + ((value3 * (-2)) * 2)), cursor2, cursor2, frame.f_3a);
    handle4 = R8U_P((R8U_A((void *) value2) + ((s32) (R8U_A((void *) cursor2) + ((frame.f_30[0] * (-2)) * 2)))) >> 2);
    GT_STORE_P(object->f_4 , R8U_P(R8U_A((void *) GT_LOAD_P(void, object->f_4)) + (frame.f_30[0] * 4)));
    if (0 < R8U_A(handle4))
    {
      handle5 = 0;
      cursor = R8U_P(R8U_A((void *) cursor2) + ((frame.f_30[0] * (-2)) * 2));
      do
      {
        word = cursor[-1];
        handle5 = R8U_P(R8U_A(handle5) + 1);
        cursor2[-2] = cursor[-2];
        cursor2[-1] = word;
        cursor = R8U_P(R8U_A((void *) cursor) + (-4));
        cursor2 = R8U_P(R8U_A((void *) cursor2) + (-4));
      }
      while (R8U_A(handle4) != R8U_A(handle5));
    }
    gen_callee_00447014(value2, R8U_P(R8U_A((void *) value2) + (frame.f_30[0] * 4)), &frame.f_38);
    return;
  }
  handle4 = R8U_P(object->f_0);
  handle3 = R8U_P((((s32) R8U_A(cursor2)) - R8U_A(handle4)) >> 2);
  frame.f_34 = R8U_A(handle3);
  if ((0x3fffffff - R8U_A(handle3)) < value3)
  {
    gen_callee3_00356ddc(gen_str_004b0afc);
  }
  handle = frame.f_30;
  if (value3 <= R8U_A(handle3))
  {
    handle = &frame.f_34;
  }
  handle2 = R8U_P(R8U_A(handle3) + (*handle));
  handle5 = R8U_P(-4);
  if (R8U_A(handle3) <= R8U_A(handle2))
  {
    offset = 0;
    handle5 = 0;
    if (handle2 == 0)
      goto label_1;
    handle5 = R8U_P(R8U_A(handle2) * 4);
  }
  offset = gen_callee_00331da0(handle5);
  handle4 = R8U_P(object->f_0);
  label_1:
  handle4 = gen_callee_0044723c(handle4, value2, offset, &frame.f_3d);

  gen_callee_0044720c(handle4, R8U_P(frame.f_30[0]), object4, &frame.f_3e);
  handle4 = gen_callee2_0044723c(value2, GT_LOAD_P(void, object->f_4), R8U_P((frame.f_30[0] * 4) + R8U_A(handle4)), &frame.f_3f);
  gen_callee_004458d4(object->f_0, GT_LOAD_P(void, object->f_4), &frame.f_40);
  if (object->f_0 != 0)
  {
    gen_callee_00331254(*((u32 *) (((void *) object) + 0x0)));
  }
  object->f_8 = R8U_P(offset + R8U_A(handle5));
  GT_STORE_P(object->f_4 , handle4);
  object->f_0 = offset;
  return;
}
