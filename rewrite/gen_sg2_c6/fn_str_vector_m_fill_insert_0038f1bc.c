/* GT PSP EBOOT 0x0038f1bc - leaf helper */
#include "gen_sg2_c6.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void fn_str_vector_m_fill_insert_0038f1bc(GenObj_sg2_c6_arg0_cd35d1 *object, void *value2, u32 value3, GenObj_sg2_c6_arg3_cd63f9 *object4)
{
  GenFrame_0038f1bc frame;
  u32 *handle;
  u32 word;
  void *handle2;
  u32 *cursor;
  void *cursor2;
  void *handle3;
  u32 *cursor3;
  s32 offset;
  void *cursor4;
  u32 *cursor5;
  frame.f_30[0] = value3;
  if (value3 == 0)
  {
    return;
  }
  cursor3 = GT_LOAD_P(void, object->f_4_ptr2);
  if (value3 <= ((u32) ((((s32) object->f_8) - ((s32)(__INTPTR_TYPE__) cursor3)) >> 3)))
  {
    frame.f_40 = object4->f_4;
    frame.f_44 = object4->f_0;
    cursor2 = (void *)(__INTPTR_TYPE__) (((s32) (((u8 *)(__INTPTR_TYPE__) ((s32)(__INTPTR_TYPE__) cursor3)) - ((u8 *) value2))) >> 3);
    if (((u32)(__INTPTR_TYPE__) cursor2) <= value3)
    {
      gen_callee_2b3316_fix284a2d_0038ebf8(cursor3, value3 - ((s32)(__INTPTR_TYPE__) cursor2), &frame.f_44, &frame.f_4b);
      handle3 = GT_LOAD_P(void, object->f_4_ptr2) + (((s32) (frame.f_30[0] - ((s32)(__INTPTR_TYPE__) cursor2))) * 8);
      GT_STORE_P(object->f_4_ptr3 , handle3);
      gen_callee_02c150_0038ebc0(value2, cursor3, handle3, &frame.f_4c);
      GT_STORE_P(object->f_4_ptr3 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, object->f_4_ptr2)) + (u32) (((s32)(__INTPTR_TYPE__) cursor2) * 8)));
      gen_callee_13165e_0038e974(value2, cursor3, &frame.f_44);
      return;
    }
    gen_callee_75f3ae_0038a770((u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) cursor3) + ((value3 * (-2)) * 4)), cursor3, cursor3, frame.f_4a);
    handle3 = (void *)(__INTPTR_TYPE__) (((s32) (((u8 *)(__INTPTR_TYPE__) ((s32)(__INTPTR_TYPE__) ((u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) cursor3) + ((frame.f_30[0] * (-2)) * 4))))) - ((u8 *) value2))) >> 3);
    GT_STORE_P(object->f_4_ptr3 , GT_LOAD_P(void, object->f_4_ptr2) + (frame.f_30[0] * 8));
    if (0 < ((s32) (((u32)(__INTPTR_TYPE__) handle3))))
    {
      cursor4 = 0;
      cursor = (u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) cursor3) + ((frame.f_30[0] * (-2)) * 4));
      do
      {
        word = cursor[-1];
        cursor4 = cursor4 + 1;
        cursor3[-2] = cursor[-2];
        cursor3[-1] = word;
        cursor = (u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) cursor) + (-8));
        cursor3 = (u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) cursor3) + (-8));
      }
      while (handle3 != cursor4);
    }
    gen_callee_13165e_0038e974(value2, (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) value2) + (frame.f_30[0] * 8)), &frame.f_44);
    return;
  }
  handle3 = (void *) GT_LOAD_P(void, object->f_0_ptr);
  cursor2 = (void *)(__INTPTR_TYPE__) (((u32) (((s32) (((s32)(__INTPTR_TYPE__) cursor3) - ((s32)(__INTPTR_TYPE__) handle3))) >> 3)));
  GT_STORE_P(frame.f_48 , cursor2);
  if (((u32) (0x1fffffff - ((s32)(__INTPTR_TYPE__) cursor2))) < value3)
  {
    gen_callee_43cf43_00356ddc(gen_str_0049b600);
  }
  handle = frame.f_30;
  if (value3 <= ((u32)(__INTPTR_TYPE__) cursor2))
  {
    handle = (void *) (&frame.f_48);
  }
  handle2 = cursor2 + (*handle);
  cursor4 = (void *) (-8);
  if (cursor2 <= handle2)
  {
    offset = 0;
    cursor4 = 0;
    if (handle2 == 0)
      goto label_1;
    cursor4 = (void *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) handle2) * 8);
  }
  offset = gen_callee_314092_00331da0(cursor4);
  handle3 = (void *) GT_LOAD_P(void, object->f_0_ptr);
  label_1:
  cursor5 = gen_callee_51f8e1_0038eb58(handle3, value2, offset, &frame.f_4d);

  gen_callee_78f7a5_0038eb90(cursor5, frame.f_30[0], object4, &frame.f_4e);
  cursor5 = gen_callee_e3c3ff_0038eb58(value2, GT_LOAD_P(void, object->f_4_ptr2), ((void *) cursor5) + (frame.f_30[0] * 8), &frame.f_4f);
  gen_callee_d65864_0038a584(object->f_0, (void *)(__INTPTR_TYPE__) object->f_4, &frame.f_50);
  if (object->f_0 != 0)
  {
    gen_callee_8940b3_00331254(object->f_0);
  }
  GT_STORE_P(object->f_8_ptr2 , offset + cursor4);
  GT_STORE_P(object->f_4_ptr1 , cursor5);
  object->f_0 = offset;
  return;
}
