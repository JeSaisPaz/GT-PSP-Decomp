/* GT PSP EBOOT 0x003e4700 - leaf helper */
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

void fn_str_vector_m_fill_insert_003e4700(GenObj_3d_retry_arg0_f2de3a *object, u8 *value2, u32 value3, GenObj_3d_retry_arg3_626013 *value4)
{
  GenFrame_003e4700 frame;
  u32 *handle;
  u8 *cursor;
  void *cursor2;
  u32 word;
  s32 offset;
  u32 old_size;
  u32 tmp_sz;
  u32 move_cnt;
  u8 *cursor4;
  u32 word2;
  u32 word3;
  u32 word4;
  u32 word5;
  u32 word6;
  frame.f_40[0] = value3;
  if (value3 != 0)
  {
    if (((u32) (((u32) (((s32) (((u8 *) GT_LOAD_P(void, object->f_8_ptr2)) - ((u8 *) GT_LOAD_P(void, object->f_4_ptr2)))) >> 6)))) < value3)
    {
      old_size = ((u32) (((s32) (((u8 *) GT_LOAD_P(void, object->f_4_ptr2)) - ((u8 *) GT_LOAD_P(void, object->f_0_ptr2)))) >> 6));
      frame.f_88 = old_size;
      if (((u32) (0x3ffffff - ((s32) old_size))) < value3)
      {
        gen_callee_43cf43_00356ddc(gen_str_0049e338);
      }
      handle = frame.f_40;
      if (value3 <= old_size)
      {
        handle = &frame.f_88;
      }
      tmp_sz = (u32) (-0x40);
      if (old_size <= (old_size + (*handle)))
      {
        tmp_sz = ((s32) (old_size + (*handle))) * 0x40;
      }
      cursor = gen_callee_9c0dd6_00257c20(tmp_sz, 4);
      cursor2 = gen_callee_3508a7_003e4588(GT_LOAD_P(void, object->f_0_ptr2), value2, cursor, &frame.f_8d);
      gen_callee_e68f70_003e44cc(cursor2, frame.f_40[0], value4, &frame.f_8e);
      cursor2 = gen_callee_455431_003e4588(value2, GT_LOAD_P(void, object->f_4_ptr2), cursor2 + (frame.f_40[0] * 0x40), &frame.f_8f);
      gen_callee_f5dc56_003e1b74(GT_LOAD_P(void, object->f_0_ptr2), GT_LOAD_P(void, object->f_4_ptr2), &frame.f_90);
      offset = object->f_0;
      if (offset != 0)
      {
        gen_callee_8d52c2_00257c54(offset, ((((s32) object->f_8) - offset) >> 6) << 6, 4);
      }
      GT_STORE_P(object->f_8_ptr1 , cursor + (s32) tmp_sz);
      GT_STORE_P(object->f_4_ptr3 , cursor2);
      GT_STORE_P(object->f_0_ptr1 , cursor);
    }
    else
    {
      frame.f_80 = value4->f_4;
      frame.f_7c = value4->f_8;
      frame.f_78 = value4->f_c;
      frame.f_74 = value4->f_10;
      frame.f_70 = value4->f_14;
      frame.f_6c = value4->f_18;
      frame.f_68 = value4->f_1c;
      GT_STORE_P(frame.f_84 , gen_tbl_004cbc90);
      gen_callee_a0a278_001f6280(frame.f_64, ((void *) value4) + 0x20);
      gen_callee_a0a278_001f6280(frame.f_54, ((void *) value4) + 0x30);
      cursor4 = GT_LOAD_P(void, object->f_4_ptr2);
      old_size = ((u32) (((s32) (cursor4 - value2)) >> 6));
      if (frame.f_40[0] < old_size)
      {
        gen_callee_d3866d_003e464c(cursor4 + ((s32) (frame.f_40[0] * (-0x40))), cursor4, cursor4, frame.f_8a);
        cursor = cursor4 + ((s32) (frame.f_40[0] * (-0x40)));
        move_cnt = ((u32) (((s32) (cursor - value2)) >> 6));
        GT_STORE_P(object->f_4_ptr2 , GT_LOAD_P(void, object->f_4_ptr2) + (frame.f_40[0] * 0x40));
        if (0 < move_cnt)
        {
          offset = 0;
          do
          {
            word = *((u32 *) (cursor + (-0x38)));
            word3 = *((u32 *) (cursor + (-0x34)));
            word2 = *((u32 *) (cursor + (-0x30)));
            word5 = *((u32 *) (cursor + (-0x2c)));
            word4 = *((u32 *) (cursor + (-0x28)));
            word6 = *((u32 *) (cursor + (-0x24)));
            *((u32 *) (cursor4 + (-0x3c))) = *((u32 *) (cursor + (-0x3c)));
            offset = offset + 1;
            *((u32 *) (cursor4 + (-0x38))) = word;
            *((u32 *) (cursor4 + (-0x34))) = word3;
            *((u32 *) (cursor4 + (-0x30))) = word2;
            *((u32 *) (cursor4 + (-0x2c))) = word5;
            *((u32 *) (cursor4 + (-0x28))) = word4;
            *((u32 *) (cursor4 + (-0x24))) = word6;
            gen_callee_ed155b_001f7570(cursor4 + (-0x20), cursor + (-0x20));
            gen_callee_ed155b_001f7570(cursor4 + (-0x10), cursor + (-0x10));
            cursor4 = cursor4 + (-0x40);
            cursor = cursor + (-0x40);
          }
          while (((u32) offset) != move_cnt);
        }
        gen_callee_70ff19_003e3828(value2, value2 + (frame.f_40[0] * 0x40), &frame.f_84);
      }
      else
      {
        gen_callee_00790f_003e434c(cursor4, frame.f_40[0] - old_size, &frame.f_84, &frame.f_8b);
        cursor = GT_LOAD_P(void, object->f_4_ptr2) + (((s32) (frame.f_40[0] - old_size)) * 0x40);
        GT_STORE_P(object->f_4_ptr1 , cursor);
        gen_callee_2cbeaf_003e4408(value2, cursor4, cursor, &frame.f_8c);
        GT_STORE_P(object->f_4_ptr3 , GT_LOAD_P(void, object->f_4_ptr2) + (((s32) old_size) * 0x40));
        gen_callee_1ff4f8_003e3828(value2, cursor4, &frame.f_84);
      }
      GT_STORE_P(frame.f_84 , gen_tbl_004cbc90);
      gen_callee_66a530_001f5b74(frame.f_54);
      gen_callee_66a530_001f5b74(frame.f_64);
      gen_callee_8c3a4a_001d2684(&frame.f_84);
    }
  }
  return;
}
