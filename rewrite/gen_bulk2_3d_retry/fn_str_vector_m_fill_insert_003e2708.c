/* GT PSP EBOOT 0x003e2708 - leaf helper */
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

void fn_str_vector_m_fill_insert_003e2708(GenObj_3d_retry_arg0_bbaa96 *object, u8 *value2, u32 value3, GenObj_3d_retry_arg3_cafcb8 *value4)
{
  GenFrame_003e2708 frame;
  u32 *handle;
  void *handle2;
  u8 *cursor;
  u32 word;
  u32 *cursor2;
  u32 *cursor3;
  s32 offset;
  u32 old_size;
  u32 tmp_sz;
  u32 tail_div;
  u32 move_cnt;
  u8 *cursor5;
  u32 word2;
  u32 word3;
  u32 word4;
  u32 word5;
  u32 word6;
  frame.f_40[0] = value3;
  if (value3 != 0)
  {
    cursor5 = GT_LOAD_P(void, object->f_4_ptr2);
    if (((u32) (((s32) ((u32) ((((u8 *) GT_LOAD_P(void, object->f_8)) - ((u8 *) cursor5)) >> 4) * 0xaaaaaaabu)))) < value3)
    {
      tmp_sz = ((u32) (((s32) (((u8 *) cursor5) - ((u8 *) GT_LOAD_P(void, object->f_0_ptr1)))) >> 4));
      old_size = ((s32) tmp_sz) * (-0x55555555);
      frame.f_78 = old_size;
      if (((((s32) tmp_sz) * 0x55555555) + 0x5555555U) < value3)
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
        tmp_sz = ((s32) (old_size + (*handle))) * 0x30;
      }
      handle2 = gen_callee_8649f4_00331840(0x10, tmp_sz);
      cursor = gen_callee_fa73c3_003e24bc(GT_LOAD_P(void, object->f_0_ptr1), value2, handle2, &frame.f_7d);
      gen_callee_17f9fd_003e254c(cursor, frame.f_40[0], value4, &frame.f_7e);
      cursor = gen_callee_88ab08_003e24bc(value2, GT_LOAD_P(void, object->f_4_ptr2), cursor + (frame.f_40[0] * 0x30), &frame.f_7f);
      gen_callee_139c61_003e1bc0(GT_LOAD_P(void, object->f_0_ptr1), GT_LOAD_P(void, object->f_4_ptr2), &frame.f_80);
      if (object->f_0 != 0)
      {
        gen_callee_8940b3_00331254(object->f_0);
      }
      GT_STORE_P(object->f_8_ptr1 , ((u8 *) handle2) + (s32) tmp_sz);
      GT_STORE_P(object->f_4_ptr1 , cursor);
      GT_STORE_P(object->f_0_ptr2 , handle2);
    }
    else
    {
      tail_div = ((s32) (cursor5 - value2)) >> 4;
      frame.f_48 = value4->f_2c;
      frame.f_54 = value4->f_20;
      frame.f_50 = value4->f_24;
      frame.f_4c = value4->f_28;
      frame.f_70 = value4->f_4;
      frame.f_6c = value4->f_8;
      frame.f_68 = value4->f_c;
      frame.f_64 = value4->f_10;
      frame.f_60 = value4->f_14;
      frame.f_5c = value4->f_18;
      frame.f_58 = value4->f_1c;
      GT_STORE_P(frame.f_74 , gen_tbl_004c9e00);
      if (value3 < ((u32) (((s32) tail_div) * (-0x55555555))))
      {
        gen_callee_b54d5c_003e242c(cursor5 + ((s32) (value3 * (-0x30))), cursor5, cursor5, frame.f_7a);
        cursor = cursor5 + ((s32) (frame.f_40[0] * (-0x30)));
        move_cnt = ((s32) ((u32) (((s32) (cursor - value2)) >> 4) * 0xaaaaaaabu));
        GT_STORE_P(object->f_4_ptr2 , GT_LOAD_P(void, object->f_4_ptr2) + (frame.f_40[0] * 0x30));
        if (0 < ((s32) move_cnt))
        {
          offset = 0;
          cursor2 = (void *) (cursor5 + 0x2c);
          cursor3 = (void *) (cursor + 0x2c);
          do
          {
            word3 = cursor3[-0x14];
            word2 = cursor3[-0x13];
            word = cursor3[-0x15];
            word5 = cursor3[-0x12];
            word4 = cursor3[-0x11];
            word6 = cursor3[-0x10];
            cursor2[-0x16] = cursor3[-0x16];
            offset = offset + 1;
            cursor2[-0x15] = word;
            cursor2[-0x14] = word3;
            cursor2[-0x13] = word2;
            cursor2[-0x12] = word5;
            cursor2[-0x11] = word4;
            cursor2[-0x10] = word6;
            cursor2[-0xf] = cursor3[-0xf];
            cursor2[-0xe] = cursor3[-0xe];
            cursor2[-0xd] = cursor3[-0xd];
            cursor2[-0xc] = cursor3[-0xc];
            cursor2 = cursor2 - 12;
            cursor3 = cursor3 - 12;
          }
          while (((u32) offset) != move_cnt);
        }
        gen_callee_2fbe06_003e1f04(value2, value2 + (frame.f_40[0] * 0x30), &frame.f_74);
      }
      else
      {
        gen_callee_134a9e_003e2674(cursor5, value3 + (((s32) tail_div) * 0x55555555), &frame.f_74, &frame.f_7b);
        cursor = GT_LOAD_P(void, object->f_4_ptr2) + ((frame.f_40[0] + (((s32) tail_div) * 0x55555555)) * 0x30);
        GT_STORE_P(object->f_4_ptr1 , cursor);
        gen_callee_ae8c05_003e25e0(value2, cursor5, cursor, &frame.f_7c);
        GT_STORE_P(object->f_4_ptr3 , GT_LOAD_P(void, object->f_4_ptr2) + (((s32) tail_div) * 0x10));
        gen_callee_3f3cb4_003e1f04(value2, cursor5, &frame.f_74);
      }
      GT_STORE_P(frame.f_74 , gen_tbl_004c9e00);
      gen_callee_8c3a4a_001d2684(&frame.f_74);
    }
  }
  return;
}
