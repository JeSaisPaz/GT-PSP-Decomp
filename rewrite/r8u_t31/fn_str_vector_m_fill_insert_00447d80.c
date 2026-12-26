/* GT PSP EBOOT 0x00447d80 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void fn_str_vector_m_fill_insert_00447d80(GenObj_t31_arg0_074413 *object, void *value2, u32 value3, GenObj_t31_arg3_21fa3a *object4)
{
  GenFrame_00447d80 frame;
  u32 *handle;
  u32 word;
  void *handle2;
  u32 word2;
  u32 word3;
  void *handle3;
  u32 word4;
  void *handle4;
  void *handle5;
  u32 word5;
  u32 *cursor;
  u32 *cursor2;
  s32 offset;
  frame.f_40[0] = value3;
  if (value3 == 0)
  {
    return;
  }
  cursor2 = GT_LOAD_P(void, object->f_4);
  if (value3 <= ((u32) (((s32) ((u32) ((object->f_8 - ((s32) R8U_A(cursor2))) >> 3) * 0xaaaaaaabu)))))
  {
    handle2 = R8U_P((((s32) R8U_A(cursor2)) - ((s32) R8U_A((void *) value2))) >> 3);
    frame.f_50 = object4->f_14;
    frame.f_64 = object4->f_0;
    frame.f_60 = object4->f_4;
    frame.f_5c = object4->f_8;
    frame.f_58 = object4->f_c;
    frame.f_54 = object4->f_10;
    if (((u32) (R8U_A(handle2) * (-0x55555555))) <= value3)
    {
      gen_callee_00446eac(cursor2, value3 + (R8U_A(handle2) * 0x55555555), &frame.f_64, &frame.f_6b);
      handle5 = R8U_P(R8U_A((void *) GT_LOAD_P(void, object->f_4)) + ((frame.f_40[0] + (R8U_A(handle2) * 0x55555555)) * 0x18));
      GT_STORE_P(object->f_4 , handle5);
      gen_callee_00446fb4(value2, cursor2, handle5, &frame.f_6c);
      GT_STORE_P(object->f_4 , R8U_P(R8U_A((void *) GT_LOAD_P(void, object->f_4)) + (R8U_A(handle2) * 8)));
      gen_callee_00446f5c(value2, R8U_A(cursor2), &frame.f_64);
      return;
    }
    gen_callee_00446d94(R8U_P(R8U_A((void *) cursor2) + ((value3 * (-6)) * 4)), cursor2, cursor2, frame.f_6a);
    handle2 = R8U_P(((s32) ((u32) ((R8U_A((void *) value2) + ((s32) (R8U_A((void *) cursor2) + ((frame.f_40[0] * (-6)) * 4)))) >> 3) * 0xaaaaaaabu)));
    GT_STORE_P(object->f_4 , R8U_P(R8U_A((void *) GT_LOAD_P(void, object->f_4)) + (frame.f_40[0] * 0x18)));
    if (0 < R8U_A(handle2))
    {
      handle5 = 0;
      cursor = R8U_P(R8U_A((void *) cursor2) + ((frame.f_40[0] * (-6)) * 4));
      do
      {
        word = cursor[-5];
        word2 = cursor[-4];
        word3 = cursor[-3];
        word4 = cursor[-2];
        word5 = cursor[-1];
        handle5 = R8U_P(R8U_A(handle5) + 1);
        cursor2[-6] = cursor[-6];
        cursor2[-5] = word;
        cursor2[-4] = word2;
        cursor2[-3] = word3;
        cursor2[-2] = word4;
        cursor2[-1] = word5;
        cursor = R8U_P(R8U_A((void *) cursor) + (-24));
        cursor2 = R8U_P(R8U_A((void *) cursor2) + (-24));
      }
      while (R8U_A(handle2) != R8U_A(handle5));
    }
    gen_callee_00446f5c(value2, R8U_P(R8U_A((void *) value2) + (frame.f_40[0] * 0x18)), &frame.f_64);
    return;
  }
  handle5 = R8U_P(object->f_0);
  handle2 = R8U_P((((s32) R8U_A(cursor2)) - R8U_A(handle5)) >> 3);
  handle4 = R8U_P(R8U_A(handle2) * (-0x55555555));
  frame.f_68 = R8U_A(handle4);
  if (((R8U_A(handle2) * 0x55555555) + 0xaaaaaaaU) < value3)
  {
    gen_callee3_00356ddc(gen_str_004b0afc);
  }
  handle = frame.f_40;
  if (value3 <= R8U_A(handle4))
  {
    handle = &frame.f_68;
  }
  handle3 = R8U_P(R8U_A(handle4) + (*handle));
  handle2 = R8U_P(-0x10);
  if (R8U_A(handle4) <= R8U_A(handle3))
  {
    offset = 0;
    handle2 = 0;
    if (handle3 == 0)
      goto label_1;
    handle2 = R8U_P(R8U_A(handle3) * 0x18);
  }
  offset = gen_callee_00331da0(handle2);
  handle5 = R8U_P(object->f_0);
  label_1:
  handle5 = gen_callee_00447568(handle5, value2, offset, &frame.f_6d);

  gen_callee_0044750c(handle5, R8U_P(frame.f_40[0]), object4, &frame.f_6e);
  handle5 = gen_callee2_00447568(value2, GT_LOAD_P(void, object->f_4), R8U_P((frame.f_40[0] * 0x18) + R8U_A(handle5)), &frame.f_6f);
  gen_callee_004458c4(object->f_0, GT_LOAD_P(void, object->f_4), &frame.f_70);
  if (object->f_0 != 0)
  {
    gen_callee_00331254(*((u32 *) (((void *) object) + 0x0)));
  }
  object->f_8 = R8U_P(offset + R8U_A(handle2));
  GT_STORE_P(object->f_4 , handle5);
  object->f_0 = offset;
  return;
}
