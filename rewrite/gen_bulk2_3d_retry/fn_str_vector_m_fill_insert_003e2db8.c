/* GT PSP EBOOT 0x003e2db8 - leaf helper */
#include "gen_bulk2_3d_retry.h"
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

void fn_str_vector_m_fill_insert_003e2db8(GenObj_3d_retry_arg0_20db09 *object, u8 *value2, u32 value3, GenObj_3d_retry_arg3_70d363 *value4)
{
  GenFrame_003e2db8 frame;
  u32 *handle;
  void *handle2;
  u8 *cursor;
  u32 word;
  GenObj_3d_retry_003e2db8_ptr3 *entry;
  s32 offset;
  GenObj_3d_retry_003e2db8_ptr3 *entry2;
  u32 old_size;
  u32 tmp_sz;
  u32 tail_div;
  u32 move_cnt;
  u8 *cursor3;
  u32 word2;
  u32 word3;
  u32 word4;
  u32 word5;
  u32 word6;
  u32 *cursor4;
  frame.f_40[0] = value3;
  if (value3 != 0)
  {
    cursor3 = GT_LOAD_P(void, object->f_4_ptr3);
    if (((u32) (((s32) ((u32) ((((u8 *) GT_LOAD_P(void, object->f_8_ptr1)) - ((u8 *) cursor3)) >> 3) * 0xcccccccdu)))) < value3)
    {
      tmp_sz = ((u32) (((s32) (((u8 *) cursor3) - ((u8 *) GT_LOAD_P(void, object->f_0_ptr1)))) >> 3));
      old_size = ((s32) tmp_sz) * (-0x33333333);
      frame.f_78 = old_size;
      if (((((s32) tmp_sz) * 0x33333333) + 0x6666666U) < value3)
      {
        gen_callee_43cf43_00356ddc(gen_str_0049e338);
      }
      handle = frame.f_40;
      if (value3 <= old_size)
      {
        handle = &frame.f_78;
      }
      tmp_sz = (u32) (-0x10);
      if (old_size <= (old_size + (*handle)))
      {
        tmp_sz = ((s32) (old_size + (*handle))) * 0x28;
      }
      handle2 = gen_callee_9c0dd6_00257c20(tmp_sz, 4);
      cursor4 = gen_callee_5c22e6_003e2bd4(GT_LOAD_P(void, object->f_0_ptr1), value2, handle2, &frame.f_7d);
      gen_callee_e4f695_003e2c50(cursor4, frame.f_40[0], value4, &frame.f_7e);
      cursor4 = gen_callee_2ee827_003e2bd4(value2, GT_LOAD_P(void, object->f_4_ptr3), (void *) (((u8 *) cursor4) + (frame.f_40[0] * 0x28)), &frame.f_7f);
      gen_callee_62cc2f_003e1c0c(GT_LOAD_P(void, object->f_0_ptr1), GT_LOAD_P(void, object->f_4_ptr3), &frame.f_80);
      offset = object->f_0;
      if (offset != 0)
      {
        gen_callee_8d52c2_00257c54(offset, ((((s32) object->f_8) - offset) >> 3) << 3, 4);
      }
      GT_STORE_P(object->f_8_ptr2 , ((u8 *) handle2) + (s32) tmp_sz);
      GT_STORE_P(object->f_4_ptr1 , cursor4);
      GT_STORE_P(object->f_0_ptr2 , handle2);
    }
    else
    {
      tail_div = ((u32) (((s32) (cursor3 - value2)) >> 3));
      frame.f_70 = value4->f_4;
      frame.f_6c = value4->f_8;
      frame.f_68 = value4->f_c;
      frame.f_64 = value4->f_10;
      frame.f_60 = value4->f_14;
      frame.f_5c = value4->f_18;
      frame.f_58 = value4->f_1c;
      frame.f_50 = value4->f_24;
      frame.f_54 = value4->f_20;
      GT_STORE_P(frame.f_74 , gen_tbl_004ca6e0);
      if (value3 < ((u32) (((s32) tail_div) * (-0x33333333))))
      {
        gen_callee_e7199b_003e2b5c(cursor3 + ((s32) (value3 * (-0x28))), cursor3, cursor3, frame.f_7a);
        cursor = cursor3 + ((s32) (frame.f_40[0] * (-0x28)));
        move_cnt = ((s32) ((u32) (((u32) (((s32) (cursor - value2)) >> 3))) * 0xcccccccdu));
        GT_STORE_P(object->f_4_ptr3 , GT_LOAD_P(void, object->f_4_ptr3) + (frame.f_40[0] * 0x28));
        if (0 < move_cnt)
        {
          entry = (void *) (cursor3 + (-8));
          entry2 = (void *) (cursor + (-8));
          offset = 0;
          do
          {
            word3 = *((u32 *) (cursor + (-0x1c)));
            word2 = *((u32 *) (cursor + (-0x18)));
            word = *((u32 *) (cursor + (-0x20)));
            word5 = *((u32 *) (cursor + (-0x14)));
            word4 = *((u32 *) (cursor + (-0x10)));
            word6 = *((u32 *) (cursor + (-0xc)));
            *((u32 *) (cursor3 + (-0x24))) = *((u32 *) (cursor + (-0x24)));
            offset = offset + 1;
            *((u32 *) (cursor3 + (-0x20))) = word;
            *((u32 *) (cursor3 + (-0x1c))) = word3;
            *((u32 *) (cursor3 + (-0x18))) = word2;
            *((u32 *) (cursor3 + (-0x14))) = word5;
            *((u32 *) (cursor3 + (-0x10))) = word4;
            *((u32 *) (cursor3 + (-0xc))) = word6;
            word2 = entry2->f_0;
            word = entry2->f_4;
            entry2 = ((void *) entry2) + (-40);
            entry->f_0 = word2;
            entry->f_4 = word;
            entry = ((void *) entry) + (-40);
            cursor = cursor + (-0x28);
            cursor3 = cursor3 + (-0x28);
          }
          while (((u32) offset) != move_cnt);
        }
        gen_callee_bc3ad5_003e1ea0(value2, value2 + (frame.f_40[0] * 0x28), &frame.f_74);
      }
      else
      {
        gen_callee_9f926d_003e2d44(cursor3, value3 + (((s32) tail_div) * 0x33333333), &frame.f_74, &frame.f_7b);
        cursor = GT_LOAD_P(void, object->f_4_ptr3) + ((frame.f_40[0] + (((s32) tail_div) * 0x33333333)) * 0x28);
        GT_STORE_P(object->f_4_ptr2 , cursor);
        gen_callee_6ccc9e_003e2cc4(value2, cursor3, cursor, &frame.f_7c);
        GT_STORE_P(object->f_4_ptr4 , GT_LOAD_P(void, object->f_4_ptr3) + (((s32) tail_div) * 8));
        gen_callee_ffd949_003e1ea0(value2, cursor3, &frame.f_74);
      }
      GT_STORE_P(frame.f_74 , gen_tbl_004ca6e0);
      gen_callee_8c3a4a_001d2684(&frame.f_74);
    }
  }
  return;
}
