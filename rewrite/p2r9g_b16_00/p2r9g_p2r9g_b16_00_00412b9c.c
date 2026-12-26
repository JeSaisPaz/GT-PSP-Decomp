/* GT PSP EBOOT 0x00412b9c - leaf helper */
#include "p2r9g_b16_00.h"
void p2r9g_p2r9g_b16_00_00412b9c(Arg0Object_73ae8d *object, u32 *object2, Arg2Object_4726ca *object3)
{
  Frame_00412b9c frame;
  void *cursor;
  s32 state;
  u32 word;
  u32 *scan_ptr;
  LocalView_p2r9g_b16_00_00412b9c_ptr3 *object_ptr;
  LocalView_p2r9g_b16_00_00412b9c_ptr3 *item_ptr;
  s32 offset;
  LocalView_p2r9g_b16_00_00412b9c_ptr4 *node_ptr;
  LocalView_p2r9g_b16_00_00412b9c_ptr5 *record_ptr;
  u32 value;
  u32 data_word;
  u8 *object_bytes = (u8 *) object;
  if (((void *) object) != object2)
  {
    record_ptr = ((void *) object) + 0x2c;
    GT_STORE_P(frame.slot_40 , (void *) (&object3->u32_3c));
    if (((void *) record_ptr) != object2)
    {
      do
      {
        frame.slot_bc = record_ptr->u32_4;
        frame.slot_c0 = record_ptr->u32_0;
        frame.slot_b4 = record_ptr->u32_c;
        frame.slot_b0 = record_ptr->u32_10;
        frame.slot_ac = record_ptr->u32_14;
        frame.slot_b8 = record_ptr->u32_8;
        frame.slot_9c = record_ptr->u32_24;
        frame.slot_a8 = record_ptr->u32_18;
        frame.slot_a4 = record_ptr->u32_1c;
        frame.slot_a0 = record_ptr->u32_20;
        frame.slot_98 = record_ptr->u32_28;
        state = FUN_00211d54(object3, &frame.slot_c0, object);
        if (state == 0)
        {
          frame.slot_94 = object3->u32_0;
          frame.slot_90 = object3->f32_4;
          frame.slot_8c = object3->f32_8;
          frame.slot_88 = object3->f32_c;
          frame.slot_84 = object3->u8_10;
          frame.slot_83 = object3->u8_11;
          frame.slot_e4 = frame.slot_b8;
          frame.slot_e0 = frame.slot_b4;
          frame.slot_ec = frame.slot_c0;
          frame.slot_dc = frame.slot_b0;
          frame.slot_d8 = frame.slot_ac;
          frame.slot_e8 = frame.slot_bc;
          frame.slot_d4 = frame.slot_a8;
          frame.slot_d0 = frame.slot_a4;
          frame.slot_cc = frame.slot_a0;
          frame.slot_c8 = frame.slot_9c;
          frame.slot_c4 = frame.slot_98;
          frame.slot_80 = object3->f32_14;
          frame.slot_7c = object3->f32_18;
          frame.slot_78 = object3->f32_1c;
          frame.slot_74 = object3->f32_20;
          frame.slot_70 = object3->f32_24;
          frame.slot_6c = object3->f32_28;
          frame.slot_68 = object3->f32_2c;
          frame.slot_64 = object3->f32_30;
          frame.slot_5c = object3->u32_38;
          frame.slot_60 = object3->u32_34;
          /* byte span of [u32_3c, u32_40), rounded down to 16 (subu; ins s0,zero,0,4) */
          cursor = (void *) ((__INTPTR_TYPE__) ((GT_LOAD_P(u32, frame.slot_40)[1] - object3->u32_3c) & 0xfffffff0));
          frame.slot_58 = 0;
          frame.slot_54 = 0;
          frame.slot_50 = 0;
          frame.slot_58 = FUN_00257c20(cursor, 4);
          frame.slot_50 = (s32) ((__INTPTR_TYPE__) (frame.slot_58 + cursor));
          frame.slot_54 = frame.slot_58;
          frame.slot_54 = FUN_fix32c528_00411f9c(GT_LOAD_P(void, object3->voidptr_3c), (void *) ((__INTPTR_TYPE__) GT_LOAD_P(u32, frame.slot_40)[1]), frame.slot_58, frame.slot_ef);
          frame.slot_4c = object3->u32_48;
          FUN_0041283c(record_ptr, &frame.slot_ec, &frame.slot_94);
          FUN_003f1b28(frame.slot_58, frame.slot_54, &frame.slot_f0);
          if (frame.slot_58 != 0)
          {
            thunk_FUN_00331254(frame.slot_58, ((frame.slot_50 - frame.slot_58) >> 4) << 4, 4);
          }
        }
        else
        {
          state = ((s32) ((u32) ((((u8 *) record_ptr) - object_bytes) >> 2) * 0xba2e8ba3u));
          if (0 < state)
          {
            item_ptr = ((void *) record_ptr) + (-44);
            offset = 0;
            scan_ptr = ((void *) record_ptr) + 0x2c;
            object_ptr = (void *) record_ptr;
            node_ptr = (void *) item_ptr;
            do
            {
              word = item_ptr->u32_4;
              offset = offset + 1;
              object_ptr->u32_0 = item_ptr->u32_0;
              object_ptr->u32_4 = word;
              if (((u32 *) (((u8 *) scan_ptr) + (-36))) != (&node_ptr->u32_8))
              {
                data_word = node_ptr->u32_8;
                value = node_ptr->u32_c;
                word = node_ptr->u32_10;
                scan_ptr[-6] = node_ptr->u32_14;
                scan_ptr[-8] = value;
                scan_ptr[-7] = word;
                scan_ptr[-9] = data_word;
              }
              if (((u32 *) (((u8 *) scan_ptr) + (-20))) == (&node_ptr->u32_18))
              {
                word = item_ptr->u32_28;
              }
              else
              {
                data_word = node_ptr->u32_18;
                value = node_ptr->u32_1c;
                word = node_ptr->u32_20;
                scan_ptr[-2] = node_ptr->u32_24;
                scan_ptr[-4] = value;
                scan_ptr[-3] = word;
                scan_ptr[-5] = data_word;
                word = item_ptr->u32_28;
              }
              item_ptr = (LocalView_p2r9g_b16_00_00412b9c_ptr3 *) (((u8 *) item_ptr) + (-44));
              object_ptr->u32_28 = word;
              object_ptr = (LocalView_p2r9g_b16_00_00412b9c_ptr3 *) (((u8 *) object_ptr) + (-44));
              scan_ptr = (u32 *) (((u8 *) scan_ptr) + (-44));
              node_ptr = (LocalView_p2r9g_b16_00_00412b9c_ptr4 *) (((u8 *) node_ptr) + (-44));
            }
            while (offset != state);
          }
          object->u32_0 = frame.slot_c0;
          object->u32_4 = frame.slot_bc;
          if (((void *) (object_bytes + 8)) != (&frame.slot_b8))
          {
            object->f32_8 = GenBitsF32((u32) frame.slot_b8);
            object->f32_c = GenBitsF32((u32) frame.slot_b4);
            object->f32_10 = GenBitsF32((u32) frame.slot_b0);
            object->f32_14 = GenBitsF32((u32) frame.slot_ac);
          }
          if (((void *) (object_bytes + 24)) != (&frame.slot_a8))
          {
            object->f32_18 = GenBitsF32((u32) frame.slot_a8);
            object->f32_1c = GenBitsF32((u32) frame.slot_a4);
            object->f32_20 = GenBitsF32((u32) frame.slot_a0);
            object->f32_24 = GenBitsF32((u32) frame.slot_9c);
          }
          object->u32_28 = frame.slot_98;
        }
        record_ptr = (LocalView_p2r9g_b16_00_00412b9c_ptr5 *) (((u8 *) record_ptr) + 44);
      }
      while (((void *) record_ptr) != object2);
    }
  }
  return;
}
