/* GT PSP EBOOT 0x003a8714 - leaf helper */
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

void fn_str_vector_m_fill_insert_003a8714(GenObj_sg2_c6_arg0_cd35d1 *object, void *value2, u32 value3, GenObj_sg2_c6_arg3_0ac038 *object4)
{
  GenFrame_003a8714 frame;
  u32 *handle;
  u32 word;
  void *handle2;
  u32 word2;
  u32 word3;
  u32 word4;
  void *cursor;
  void *handle3;
  u32 word5;
  u32 word6;
  u32 *cursor2;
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
  if (value3 <= ((u32) ((((s32) object->f_8) - ((s32)(__INTPTR_TYPE__) cursor3)) >> 5)))
  {
    frame.f_38 = object4->f_1c;
    frame.f_54 = object4->f_0;
    frame.f_50 = object4->f_4;
    frame.f_4c = object4->f_8;
    frame.f_44 = object4->f_10;
    frame.f_40 = object4->f_14;
    frame.f_3c = object4->f_18;
    frame.f_48 = object4->f_c;
    cursor = (void *)(__INTPTR_TYPE__) (((s32) (((u8 *)(__INTPTR_TYPE__) ((s32)(__INTPTR_TYPE__) cursor3)) - ((u8 *) value2))) >> 5);
    if (((u32)(__INTPTR_TYPE__) cursor) <= value3)
    {
      gen_callee_e630ec_fix97c44c_003a8688(cursor3, value3 - ((s32)(__INTPTR_TYPE__) cursor), &frame.f_54, &frame.f_5b);
      handle3 = GT_LOAD_P(void, object->f_4_ptr2) + (((s32) (frame.f_30[0] - ((s32)(__INTPTR_TYPE__) cursor))) * 0x20);
      GT_STORE_P(object->f_4_ptr3 , handle3);
      gen_callee_08ba88_003a8618(value2, cursor3, handle3, &frame.f_5c);
      GT_STORE_P(object->f_4_ptr3 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, object->f_4_ptr2)) + (u32) (((s32)(__INTPTR_TYPE__) cursor) * 0x20)));
      gen_callee_ab6ba8_003a83c0(value2, cursor3, &frame.f_54);
      return;
    }
    gen_callee_3d03b7_003a8354((u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) cursor3) + ((value3 * (-8)) * 4)), cursor3, cursor3, frame.f_5a);
    handle3 = (void *)(__INTPTR_TYPE__) (((s32) (((u8 *)(__INTPTR_TYPE__) ((s32)(__INTPTR_TYPE__) ((u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) cursor3) + ((frame.f_30[0] * (-8)) * 4))))) - ((u8 *) value2))) >> 5);
    GT_STORE_P(object->f_4_ptr3 , GT_LOAD_P(void, object->f_4_ptr2) + (frame.f_30[0] * 0x20));
    if (0 < ((s32) (((u32)(__INTPTR_TYPE__) handle3))))
    {
      cursor4 = 0;
      cursor2 = (u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) cursor3) + ((frame.f_30[0] * (-8)) * 4));
      do
      {
        word = cursor2[-7];
        word2 = cursor2[-6];
        word3 = cursor2[-5];
        word4 = cursor2[-4];
        word5 = cursor2[-3];
        word6 = cursor2[-2];
        cursor3[-8] = cursor2[-8];
        cursor4 = cursor4 + 1;
        cursor3[-7] = word;
        cursor3[-6] = word2;
        cursor3[-5] = word3;
        cursor3[-4] = word4;
        cursor3[-3] = word5;
        cursor3[-2] = word6;
        *((u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) cursor3) + (-4))) = *((u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) cursor2) + (-4)));
        cursor2 = (u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) cursor2) + (-32));
        cursor3 = (u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) cursor3) + (-32));
      }
      while (handle3 != cursor4);
    }
    gen_callee_ab6ba8_003a83c0(value2, (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) value2) + (frame.f_30[0] * 0x20)), &frame.f_54);
    return;
  }
  handle3 = (void *) GT_LOAD_P(void, object->f_0_ptr);
  cursor = (void *)(__INTPTR_TYPE__) (((u32) (((s32) (((s32)(__INTPTR_TYPE__) cursor3) - ((s32)(__INTPTR_TYPE__) handle3))) >> 5)));
  GT_STORE_P(frame.f_58 , cursor);
  if (((u32) (0x7ffffff - ((s32)(__INTPTR_TYPE__) cursor))) < value3)
  {
    gen_callee_43cf43_00356ddc(gen_str_0049c8a4);
  }
  handle = frame.f_30;
  if (value3 <= ((u32)(__INTPTR_TYPE__) cursor))
  {
    handle = (void *) (&frame.f_58);
  }
  handle2 = cursor + (*handle);
  cursor4 = (void *) (-0x20);
  if (cursor <= handle2)
  {
    offset = 0;
    cursor4 = 0;
    if (handle2 == 0)
      goto label_1;
    cursor4 = (void *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) handle2) * 0x20);
  }
  offset = gen_callee_314092_00331da0(cursor4);
  label_1:
  cursor5 = gen_callee_5764ac_003a853c(handle3, value2, offset, &frame.f_5d);

  gen_callee_7ffe30_003a85ac(cursor5, frame.f_30[0], object4, &frame.f_5e);
  cursor5 = gen_callee_9acc40_003a853c(value2, GT_LOAD_P(void, object->f_4_ptr2), ((void *) cursor5) + (frame.f_30[0] * 0x20), &frame.f_5f);
  gen_callee_f99b8c_003a8238(object->f_0, (void *)(__INTPTR_TYPE__) object->f_4, &frame.f_60);
  if (object->f_0 != 0)
  {
    gen_callee_8940b3_00331254(object->f_0);
  }
  GT_STORE_P(object->f_8_ptr2 , offset + cursor4);
  GT_STORE_P(object->f_4_ptr1 , cursor5);
  object->f_0 = offset;
  return;
}
