/* GT PSP EBOOT 0x003bb0d0 - leaf helper */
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

void fn_str_vector_m_fill_insert_003bb0d0(GenObj_sg2_c6_arg0_bbaa96 *object, s32 value2, u32 value3, GenObj_sg2_c6_arg3_e21b16 *value4)
{
  GenFrame_003bb0d0 frame;
  u32 word;
  u32 *handle;
  u32 word2;
  void *handle2;
  void *cursor;
  u8 *cursor2;
  s32 offset;
  void *handle3;
  u8 *cursor3;
  frame.f_30[0] = value3;
  if (value3 == 0)
  {
    return;
  }
  if (value3 <= ((u32) (((u32) (((s32) (((u8 *) GT_LOAD_P(void, object->f_8)) - ((u8 *) GT_LOAD_P(void, object->f_4_ptr2)))) >> 4)))))
  {
    gen_callee_52a079_0039032c(&frame.f_44, value4);
    cursor2 = GT_LOAD_P(void, object->f_4_ptr2);
    frame.f_38 = value4->f_c;
    frame.f_40 = value4->f_4;
    frame.f_3c = value4->f_8;
    cursor = (void *)(__INTPTR_TYPE__) (((u32) (((s32) (((s32)(__INTPTR_TYPE__) cursor2) - value2)) >> 4)));
    if (frame.f_30[0] < ((u32)(__INTPTR_TYPE__) cursor))
    {
      gen_callee_b7efee_003baf50(cursor2 + ((s32) (frame.f_30[0] * (-0x10))), cursor2, cursor2, &frame.f_49);
      cursor3 = cursor2 + ((s32) (frame.f_30[0] * (-0x10)));
      handle3 = (void *)(__INTPTR_TYPE__) (((u32) (((s32) (((s32)(__INTPTR_TYPE__) cursor3) - value2)) >> 4)));
      object->f_4 = object->f_4 + (frame.f_30[0] * 0x10);
      if (0 < ((s32) (((u32)(__INTPTR_TYPE__) handle3))))
      {
        offset = 0;
        do
        {
          gen_callee_7daaf7_003917d8(cursor2 + (-0x10), cursor3 + (-0x10));
          word = *((u32 *) (cursor3 + (-8)));
          word2 = *((u32 *) (cursor3 + (-4)));
          offset = offset + 1;
          *((u32 *) (cursor2 + (-0xc))) = *((u32 *) (cursor3 + (-0xc)));
          *((u32 *) (cursor2 + (-8))) = word;
          *((u32 *) (cursor2 + (-4))) = word2;
          cursor3 = cursor3 + (-0x10);
          cursor2 = cursor2 + (-0x10);
        }
        while (((u32) offset) != ((u32)(__INTPTR_TYPE__) handle3));
      }
      gen_callee_4ba077_003b9954(value2, value2 + (frame.f_30[0] * 0x10), &frame.f_44);
    }
    else
    {
      gen_callee_a6038d_fix7c4c0b_003bafc8(cursor2, frame.f_30[0] - ((s32)(__INTPTR_TYPE__) cursor), &frame.f_44, &frame.f_4a);
      cursor3 = GT_LOAD_P(void, object->f_4_ptr2) + (((s32) (frame.f_30[0] - ((s32)(__INTPTR_TYPE__) cursor))) * 0x10);
      GT_STORE_P(object->f_4_ptr1 , cursor3);
      gen_callee_3357f0_003bb048(value2, cursor2, cursor3, &frame.f_4b);
      GT_STORE_P(object->f_4_ptr3 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, object->f_4_ptr2)) + (u32) (((s32)(__INTPTR_TYPE__) cursor) * 0x10)));
      gen_callee_ff3f14_003b9954(value2, cursor2, &frame.f_44);
    }
    if ((GT_LOAD_P(u8, frame.f_44) + (-0xc)) == gen_arru8_00571298)
    {
      return;
    }
    cursor2 = gen_callee_4bdea5_0035c804(GT_LOAD_P(u8, frame.f_44) + (-4), 0xffffffff);
    if (((s32) (((u32)(__INTPTR_TYPE__) cursor2))) < 1)
    {
      gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_44) + (-0xc), &frame.f_50);
      return;
    }
    return;
  }
  cursor2 = GT_LOAD_P(void, object->f_0_ptr1);
  cursor = (void *) ((((u8 *) GT_LOAD_P(void, object->f_4_ptr2)) - ((u8 *) cursor2)) >> 4);
  GT_STORE_P(frame.f_48 , cursor);
  if (((u32) (0xfffffff - ((s32)(__INTPTR_TYPE__) cursor))) < value3)
  {
    gen_callee_43cf43_00356ddc(gen_str_0049cdc4);
  }
  handle = frame.f_30;
  if (value3 <= ((u32)(__INTPTR_TYPE__) cursor))
  {
    handle = (void *) (&frame.f_48);
  }
  handle2 = cursor + (*handle);
  cursor3 = (u8 *) (-0x10);
  if (cursor <= handle2)
  {
    cursor3 = (u8 *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) handle2) * 0x10);
    handle3 = 0;
    if (handle2 == 0)
      goto label_1;
  }
  handle3 = gen_callee_072ad9_00331da0(cursor3);
  cursor2 = GT_LOAD_P(void, object->f_0_ptr1);
  label_1:
  cursor2 = gen_callee_cce61e_003ba8d0(cursor2, value2, handle3, &frame.f_4c);

  gen_callee_cd3cdd_003ba850(cursor2, frame.f_30[0], value4, &frame.f_4d);
  cursor2 = gen_callee_c81f0c_003ba8d0(value2, (void *)(__INTPTR_TYPE__) object->f_4, cursor2 + (frame.f_30[0] * 0x10), &frame.f_4e);
  gen_callee_ddbc00_003babe4(GT_LOAD_P(void, object->f_0_ptr1), GT_LOAD_P(void, object->f_4_ptr2), &frame.f_4f);
  if (object->f_0 != 0)
  {
    gen_callee_9c76c8_00331254(*((u32 *) (((u8 *) object) + 0x0)));
  }
  GT_STORE_P(object->f_8_ptr1 , (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle3) + ((u32)(__INTPTR_TYPE__) cursor3)));
  GT_STORE_P(object->f_4_ptr1 , cursor2);
  GT_STORE_P(object->f_0_ptr2 , handle3);
  return;
}
