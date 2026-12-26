/* GT PSP EBOOT 0x00439298 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void fn_str_vector_m_fill_insert_00439298(GenObj_t31_arg0_42cc3f *object, void *value2, u32 value3, u32 *object4)
{
  GenFrame_00439298 frame;
  u32 *handle;
  u32 state;
  u32 offset;
  u32 state2;
  void *handle2;
  void *cursor;
  void *handle3;
  frame.f_30[0] = value3;
  if (value3 != 0)
  {
    cursor = GT_LOAD_P(void, object->f_4);
    if (((u32) (((s32) (((void *) GT_LOAD_P(u8, object->f_8)) - ((void *) cursor))) >> 2)) < value3)
    {
      state2 = 0x3fffffff;
      offset = ((s32) (((void *) cursor) - ((void *) GT_LOAD_P(u32, object->f_0)))) >> 2;
      frame.f_3c[0] = offset;
      if ((0x3fffffff - offset) < value3)
      {
        gen_callee3_00356ddc(gen_str_004b0930);
      }
      handle = frame.f_30;
      if (value3 <= offset)
      {
        handle = frame.f_3c;
      }
      state = offset + (*handle);
      if ((offset + (*handle)) < offset)
      {
        state = state2;
      }
      if (state2 < state)
      {
        gen_callee_003569c8();
      }
      cursor = gen_callee_0035e344(state * 4);
      handle2 = R8U_P((s32) (((void *) value2) - ((void *) GT_LOAD_P(u32, object->f_0))));
      gen_callee2_00375bac(cursor, GT_LOAD_P(u32, object->f_0), R8U_A(handle2));
      handle2 = R8U_P(R8U_A(cursor) + R8U_A(handle2));
      gen_callee_0043909c(handle2, R8U_P(frame.f_30[0]), object4, &frame.f_40);
      handle3 = GT_LOAD_P(void, object->f_4);
      handle2 = R8U_P(R8U_A((void *) handle2) + (frame.f_30[0] * 4));
      gen_callee2_00375bac(handle2, value2, R8U_P(R8U_A((void *) value2) + R8U_A(handle3)));
      if (GT_LOAD_P(u32, object->f_0) != 0)
      {
        gen_callee_00360654(*((u32 *) (((u8 *) object) + 0x0)));
      }
      GT_STORE_P(object->f_8 , R8U_P(R8U_A((void *) cursor) + (state * 4)));
      GT_STORE_P(object->f_4 , R8U_P(R8U_A(handle2) + (R8U_A((void *) value2) + R8U_A(handle3))));
      GT_STORE_P(object->f_0 , cursor);
    }
    else
    {
      frame.f_3c[0] = *object4;
      offset = ((s32) (((void *) cursor) - ((void *) value2))) >> 2;
      if (value3 < offset)
      {
        handle2 = R8U_P(R8U_A((void *) cursor) + (value3 * (-4)));
        gen_callee3_00375bac(cursor, handle2, (s32) (((void *) cursor) - ((void *) handle2)));
        GT_STORE_P(object->f_4 , R8U_P(R8U_A((void *) GT_LOAD_P(void, object->f_4)) + (frame.f_30[0] * 4)));
        gen_callee4_00375bac(R8U_P(R8U_A((void *) cursor) - (((R8U_A(cursor) + (frame.f_30[0] * (-4))) - R8U_A(value2)) & 0xfffffffc)), value2, (((R8U_A(cursor) + (frame.f_30[0] * (-4))) - R8U_A(value2)) & 0xfffffffc));
        gen_callee_004390a4(value2, R8U_P(R8U_A(value2) + (frame.f_30[0] * 4)), frame.f_3c);
      }
      else
      {
        gen_callee_00438f94(cursor, value3 - offset, frame.f_3c, frame.f_3f);
        handle2 = R8U_P(R8U_A(GT_LOAD_P(void, object->f_4)) + ((frame.f_30[0] - offset) * 4));
        GT_STORE_P(object->f_4 , handle2);
        gen_callee3_00375bac(handle2, value2, cursor - value2);
        GT_STORE_P(object->f_4 , R8U_P(R8U_A(GT_LOAD_P(void, object->f_4)) + (offset * 4)));
        gen_callee_004390a4(value2, R8U_A(cursor), frame.f_3c);
      }
    }
  }
  return;
}
