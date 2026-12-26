/* GT PSP EBOOT 0x003e3dcc - leaf helper */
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

void fn_str_vector_m_fill_insert_003e3dcc(GenObj_3d_retry_arg0_20db09 *object, u8 *value2, u32 value3, GenObj_3d_retry_arg3_afed93 *value4)
{
  GenFrame_003e3dcc frame;
  u32 *handle;
  void *handle2;
  u8 *cursor;
  u32 word;
  u8 *cursor2;
  s32 offset;
  u32 old_size;
  u32 tmp_sz;
  u32 tail_div;
  u32 move_cnt;
  u32 word2;
  u32 word3;
  u32 word4;
  u32 word5;
  u32 word6;
  u32 *cursor4;
  frame.f_40[0] = value3;
  if (value3 != 0)
  {
    if (((u32) (((s32) ((u32) (((s32) (((u8 *) GT_LOAD_P(void, object->f_8_ptr1)) - ((u8 *) GT_LOAD_P(void, object->f_4_ptr3)))) >> 5) * 0xaaaaaaabu)))) < value3)
    {
      tmp_sz = ((s32) (((u8 *) GT_LOAD_P(void, object->f_4_ptr3)) - ((u8 *) GT_LOAD_P(void, object->f_0_ptr1)))) >> 5;
      old_size = ((s32) tmp_sz) * (-0x55555555);
      frame.f_a8[0] = old_size;
      if (((((s32) tmp_sz) * 0x55555555) + 0x2aaaaaaU) < value3)
      {
        gen_callee_43cf43_00356ddc(gen_str_0049e338);
      }
      handle = frame.f_40;
      if (value3 <= old_size)
      {
        handle = frame.f_a8;
      }
      tmp_sz = (u32) (-0x40);
      if (old_size <= (old_size + (*handle)))
      {
        tmp_sz = ((s32) (old_size + (*handle))) * 0x60;
      }
      handle2 = gen_callee_9c0dd6_00257c20(tmp_sz, 4);
      cursor4 = gen_callee_14846e_003e3bdc(GT_LOAD_P(void, object->f_0_ptr1), value2, handle2, &frame.f_ad);
      gen_callee_461fc4_003e3ae0(cursor4, frame.f_40[0], value4, &frame.f_ae);
      cursor4 = gen_callee_a9a16c_003e3bdc(value2, GT_LOAD_P(void, object->f_4_ptr3), (void *) (((u8 *) cursor4) + (frame.f_40[0] * 0x60)), &frame.f_af);
      gen_callee_6f4c1e_003e1c58(GT_LOAD_P(void, object->f_0_ptr1), GT_LOAD_P(void, object->f_4_ptr3), &frame.f_b0);
      offset = object->f_0;
      if (offset != 0)
      {
        gen_callee_8d52c2_00257c54(offset, ((((s32) object->f_8) - offset) >> 5) << 5, 4);
      }
      GT_STORE_P(object->f_8_ptr2 , ((u8 *) handle2) + (s32) tmp_sz);
      GT_STORE_P(object->f_4_ptr1 , cursor4);
      GT_STORE_P(object->f_0_ptr2 , handle2);
    }
    else
    {
      frame.f_9c = value4->f_4;
      frame.f_98 = value4->f_8;
      frame.f_94 = value4->f_c;
      frame.f_90 = value4->f_10;
      frame.f_8c = value4->f_14;
      frame.f_88 = value4->f_18;
      frame.f_84 = value4->f_1c;
      GT_STORE_P(frame.f_a0 , gen_tbl_004cbf88);
      gen_callee_463532_0016018c(frame.f_80, ((void *) value4) + 0x20);
      frame.f_70 = value4->f_30;
      gen_callee_463532_0016018c(frame.f_60, ((void *) value4) + 0x40);
      cursor2 = GT_LOAD_P(void, object->f_4_ptr3);
      frame.f_50 = value4->f_50;
      tail_div = ((s32) (cursor2 - value2)) >> 5;
      if (frame.f_40[0] < ((u32) (((s32) tail_div) * (-0x55555555))))
      {
        gen_callee_dc90ed_003e3cd8(cursor2 + ((s32) (frame.f_40[0] * (-0x60))), cursor2, cursor2, frame.f_aa);
        cursor = cursor2 + ((s32) (frame.f_40[0] * (-0x60)));
        move_cnt = ((s32) ((u32) (((s32) (cursor - value2)) >> 5) * 0xaaaaaaabu));
        GT_STORE_P(object->f_4_ptr3 , GT_LOAD_P(void, object->f_4_ptr3) + (frame.f_40[0] * 0x60));
        if (0 < move_cnt)
        {
          offset = 0;
          do
          {
            word = *((u32 *) (cursor + (-0x58)));
            word3 = *((u32 *) (cursor + (-0x54)));
            word2 = *((u32 *) (cursor + (-0x50)));
            word5 = *((u32 *) (cursor + (-0x4c)));
            word4 = *((u32 *) (cursor + (-0x48)));
            word6 = *((u32 *) (cursor + (-0x44)));
            *((u32 *) (cursor2 + (-0x5c))) = *((u32 *) (cursor + (-0x5c)));
            *((u32 *) (cursor2 + (-0x58))) = word;
            *((u32 *) (cursor2 + (-0x54))) = word3;
            *((u32 *) (cursor2 + (-0x50))) = word2;
            *((u32 *) (cursor2 + (-0x4c))) = word5;
            *((u32 *) (cursor2 + (-0x48))) = word4;
            *((u32 *) (cursor2 + (-0x44))) = word6;
            if ((cursor2 + (-0x40)) != (cursor + (-0x40)))
            {
              gen_callee_faee2c_001601c4(cursor2 + (-0x40), cursor + (-0x40));
              *((u32 *) (cursor2 + (-0x30))) = *((u32 *) (cursor + (-0x30)));
            }
            if ((cursor2 + (-0x20)) != (cursor + (-0x20)))
            {
              gen_callee_faee2c_001601c4(cursor2 + (-0x20), cursor + (-0x20));
              *((u32 *) (cursor2 + (-0x10))) = *((u32 *) (cursor + (-0x10)));
            }
            offset = offset + 1;
            cursor2 = cursor2 + (-0x60);
            cursor = cursor + (-0x60);
          }
          while (((u32) offset) != move_cnt);
        }
        gen_callee_679e26_003e3730(value2, value2 + (frame.f_40[0] * 0x60), &frame.f_a0);
      }
      else
      {
        gen_callee_9bed3a_003e38e8(cursor2, frame.f_40[0] + (((s32) tail_div) * 0x55555555), &frame.f_a0, &frame.f_ab);
        cursor = GT_LOAD_P(void, object->f_4_ptr3) + ((frame.f_40[0] + (((s32) tail_div) * 0x55555555)) * 0x60);
        GT_STORE_P(object->f_4_ptr2 , cursor);
        gen_callee_f76ad4_003e39e4(value2, cursor2, cursor, &frame.f_ac);
        GT_STORE_P(object->f_4_ptr4 , GT_LOAD_P(void, object->f_4_ptr3) + (((s32) tail_div) * 0x20));
        gen_callee_b2c3e9_003e3730(value2, cursor2, &frame.f_a0);
      }
      GT_STORE_P(frame.f_a0 , gen_tbl_004cbf88);
      gen_callee_8c3a4a_001d2684(&frame.f_a0);
    }
  }
  return;
}
