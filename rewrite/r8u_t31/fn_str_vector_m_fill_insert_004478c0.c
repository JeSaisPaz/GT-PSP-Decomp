/* GT PSP EBOOT 0x004478c0 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void fn_str_vector_m_fill_insert_004478c0(GenObj_t31_arg0_6b2919 *object, void *value2, u32 value3, u16 *object4)
{
  GenFrame_004478c0 frame;
  u32 *handle;
  void *handle2;
  void *handle3;
  void *cursor;
  void *handle4;
  s32 offset;
  frame.f_30[0] = value3;
  if (value3 == 0)
  {
    return;
  }
  handle4 = GT_LOAD_P(void, object->f_4);
  if (value3 <= ((u32) (((s32) (((void *) GT_LOAD_P(u8, object->f_8)) - ((void *) handle4))) >> 1)))
  {
    handle3 = R8U_P(((s32) (((void *) handle4) - ((void *) value2))) >> 1);
    *((u16 *) (void *) frame.f_38) = (u16) (*object4);
    if (value3 < R8U_A(handle3))
    {
      gen_callee_004459c0(R8U_P(R8U_A((void *) handle4) + (value3 * (-2))), handle4, handle4, frame.f_3a);
      GT_STORE_P(object->f_4 , R8U_P(R8U_A((void *) GT_LOAD_P(void, object->f_4)) + (frame.f_30[0] * 2)));
      gen_callee4_00375bac(R8U_P(R8U_A((void *) handle4) - ((R8U_A((u8 *) R8U_P(R8U_P(R8U_A((void *) handle4) + (frame.f_30[0] * (-2))))) - R8U_A(value2)) & 0xfffffffe)), value2, ((R8U_A((u8 *) R8U_P(R8U_P(R8U_A((void *) handle4) + (frame.f_30[0] * (-2))))) - R8U_A(value2)) & 0xfffffffe));
      gen_callee_00446f08(value2, R8U_P(R8U_A((void *) value2) + (frame.f_30[0] * 2)), frame.f_38);
      return;
    }
    gen_callee_00446e20(handle4, R8U_P(value3 - R8U_A(handle3)), frame.f_38, &frame.f_3b);
    cursor = R8U_P(R8U_A((void *) GT_LOAD_P(void, object->f_4)) + ((frame.f_30[0] - R8U_A(handle3)) * 2));
    GT_STORE_P(object->f_4 , cursor);
    gen_callee_00446f2c(value2, handle4, cursor, &frame.f_3c);
    GT_STORE_P(object->f_4 , R8U_P(R8U_A((void *) GT_LOAD_P(void, object->f_4)) + (R8U_A(handle3) * 2)));
    gen_callee_00446f08(value2, R8U_A(handle4), frame.f_38);
    return;
  }
  cursor = R8U_P(object->f_0);
  handle3 = R8U_P((((void *) handle4) - cursor) >> 1);
  frame.f_38[0] = R8U_A(handle3);
  if ((0x7fffffff - R8U_A(handle3)) < value3)
  {
    gen_callee3_00356ddc(gen_str_004b0afc);
  }
  handle = frame.f_30;
  if (value3 <= R8U_A(handle3))
  {
    handle = frame.f_38;
  }
  handle2 = R8U_P(R8U_A(handle3) + (*handle));
  handle4 = R8U_P(-2);
  if (R8U_A(handle3) <= R8U_A(handle2))
  {
    offset = 0;
    handle4 = 0;
    if (handle2 == 0)
      goto label_1;
    handle4 = R8U_P(R8U_A(handle2) * 2);
  }
  offset = gen_callee_00331da0(handle4);
  cursor = R8U_P(object->f_0);
  label_1:
  cursor = gen_callee3_00442fa4(cursor, value2, offset, &frame.f_3d);

  gen_callee_0044713c(cursor, R8U_P(frame.f_30[0]), object4, &frame.f_3e);
  cursor = gen_callee2_00442fa4(value2, GT_LOAD_P(void, object->f_4), R8U_P((frame.f_30[0] * 2) + R8U_A(cursor)), &frame.f_3f);
  gen_callee_004459b0(object->f_0, GT_LOAD_P(void, object->f_4), &frame.f_40);
  if (object->f_0 != 0)
  {
    gen_callee_00331254(*((u32 *) (((void *) object) + 0x0)));
  }
  GT_STORE_P(object->f_8 , R8U_P(R8U_A((void *) handle4) + offset));
  GT_STORE_P(object->f_4 , cursor);
  object->f_0 = offset;
  return;
}
