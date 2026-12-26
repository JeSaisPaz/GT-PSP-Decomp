/* GT PSP EBOOT 0x00303acc - leaf helper */
#include "p2r9g_b12_00.h"
void p2r9g_p2r9g_b12_00_00303acc(float fvalue, Arg1Object_7ca6f1 *object2, Arg2Object_2bdea6 *object3, s16 *object4)
{
  Frame_00303acc frame GT_FRAME_INIT; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  s16 state;
  u32 result;
  u32 call_result;
  s32 offset;
  LocalView_p2r9g_b12_00_00303acc_tmp4 *object_ptr;
  LocalView_p2r9g_b12_00_00303acc_tmp5 *item_ptr;
  LocalView_p2r9g_b12_00_00303acc_ptr *node_ptr;
  void *aux_ptr;
  s32 delta;
  LocalView_p2r9g_b12_00_00303acc_ptr2 *record_ptr;
  float value_f;
  fvalue = GenDivF(1.0f, fvalue);
  record_ptr = (void *) (&object3->ptr_60);
  aux_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
  object2->s32_34 = 0;
  object2->s32_38 = 0;
  object2->s32_3c = 0;
  frame.slot_54 = (((s32) ((u32) ((GT_LOAD_P(u8, object2->ptr_4) - ((u8 *) aux_ptr)) >> 4) * 0xb6db6db7u))) + (-6);
  frame.slot_b0 = (((u32) (((u32) GenLoadLE(&frame.slot_b0, 1, 3)) & 16777215)) << 8) | (((u32) 0xb7) & 255);
  value_f = GenMulF(fvalue, (float) object2->f32_4c);
  frame.slot_60 = object2->s32_c;
  node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00303acc_ptr, object2->ptr_18);
  GT_STORE_P(frame.slot_88 , (void *) (GT_LOAD_P(void, object3->voidptr_0) + ((*object4) * 0xf0)));
  GT_STORE_P(frame.slot_5c , (void *) (&object2->ptr_18));
  GT_STORE_P(frame.slot_58 , (void *) (&object2->s32_c));
  GT_STORE_P(frame.slot_4c , (void *) (&object3->ptr_44));
  frame.slot_90 = frame.slot_b0;
  GT_STORE_P(frame.slot_84 , 0);
  GT_STORE_P(frame.slot_8c , (void *) object3);
  do
  {
    if (GT_LOAD_P(Arg2Object_2bdea6, frame.slot_88) == 0)
    {
      FUN_00301d24(fvalue, object2, object3);
      return;
    }
    if ((-1) < GT_LOAD_P(Arg2Object_2bdea6, frame.slot_88)->s16_ec)
    {
      GT_LOAD_P(Arg2Object_2bdea6, frame.slot_88)->u16_e2 = GT_LOAD_P(Arg2Object_2bdea6, frame.slot_88)->u16_e2 & 0xfffb;
      GT_STORE_P(frame.slot_50 , (Arg2Object_2bdea6 *) ((__INTPTR_TYPE__) (((s32) ((u32) (((u32) ((__UINTPTR_TYPE__) ((LocalView_p2r9g_b12_00_NestedView_00303acc_1 *) (((u8 *) GT_LOAD_P(Arg2Object_2bdea6, frame.slot_88)) - object3->s32_0)))) >> 4) * 0xeeeeeeefu)))));
      result = FUN_00301788(object2, GT_LOAD_P(Arg2Object_2bdea6, frame.slot_88), (s32) (gt_u32_from_ptr(GT_LOAD_P(Arg2Object_2bdea6, frame.slot_88)) - gt_u32_from_ptr(GT_LOAD_P(void, object3->voidptr_0))) / 0xf0);
      GT_STORE_P(frame.slot_7c , (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00303acc_tmp4, frame.slot_4c));
      frame.slot_74 = 0;
      object_ptr = (LocalView_p2r9g_b12_00_00303acc_tmp4 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00303acc_tmp4, object3->ptr_44)) + (GT_LOAD_P(Arg2Object_2bdea6, frame.slot_88)->s16_ec * 8));
      GT_STORE_P(frame.slot_78 , (void *) object_ptr);
      for (; object_ptr != 0; object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b12_00_00303acc_tmp4, frame.slot_4c)->voidptr_0) + (object_ptr->s16_6 * 8))
      {
        frame.slot_64 = 0;
        item_ptr = (LocalView_p2r9g_b12_00_00303acc_tmp5 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00303acc_tmp5, object3->ptr_60)) + (object_ptr->s16_4 * 0x54));
        GT_STORE_P(frame.slot_6c , (void *) record_ptr);
        GT_STORE_P(frame.slot_68 , (void *) item_ptr);
        while (item_ptr != 0)
        {
          if (object_ptr->s16_2 < 0)
          {
            if (item_ptr->s8_50 == '\x04')
            {
              delta = FUN_003023fc(value_f, gt_fpu_from_bits(object2->s32_54), aux_ptr, frame.slot_60, item_ptr, GT_LOAD_P(Arg2Object_2bdea6, frame.slot_88), result);
            }
            else
            {
              delta = FUN_003026b8(value_f, gt_fpu_from_bits(object2->s32_50), aux_ptr, frame.slot_60, item_ptr, GT_LOAD_P(Arg2Object_2bdea6, frame.slot_88), result, object2->s32_3c);
            }
          }
          else
          {
            delta = object3->s32_0 + (object_ptr->s16_2 * 0xf0);
            call_result = FUN_f4d7_00301788(object2, delta, object_ptr->s16_2);
            if (item_ptr->s8_50 == '\x04')
            {
              delta = FUN_ec3d_00302c10(value_f, gt_fpu_from_bits(object2->s32_54), aux_ptr, frame.slot_60, item_ptr, GT_LOAD_P(Arg2Object_2bdea6, frame.slot_88), delta, result, call_result);
            }
            else
              if (item_ptr->s8_50 == '\x05')
            {
              delta = FUN_00303048(value_f, gt_fpu_from_bits(object2->s32_54), aux_ptr, frame.slot_60, item_ptr, GT_LOAD_P(Arg2Object_2bdea6, frame.slot_88), delta, result, object2->s32_54);
            }
            else
            {
              delta = FUN_00303630(value_f, gt_fpu_from_bits(object2->s32_50), aux_ptr, frame.slot_60, item_ptr, GT_LOAD_P(Arg2Object_2bdea6, frame.slot_88), delta, result, call_result, object2->s32_3c);
            }
          }
          offset = record_ptr->s32_0;
          node_ptr->s16_2 = (s16) delta;
          node_ptr->s16_0 = ((s16) (((u32) (((s32) (((s32) ((__INTPTR_TYPE__) ((void *) item_ptr))) - offset)) >> 2)))) * (-0x30c3);
          aux_ptr = ((u8 *) aux_ptr) + (delta * 0x70);
          node_ptr = ((void *) node_ptr) + 4;
          offset = object2->s32_3c;
          object2->s32_38 = object2->s32_38 + 1;
          object2->s32_3c = delta + offset;
          if (((delta + offset) < frame.slot_54) && (object2->s32_34 < object2->s32_30))
          {
            state = item_ptr->s16_52;
          }
          else
          {
            FUN_00301d24(fvalue, object2, object3);
            frame.slot_60 = GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_00303acc_2, frame.slot_58)->u32_0;
            node_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b12_00_00303acc_ptr, frame.slot_5c)->voidptr_0);
            object2->s32_34 = 0;
            object2->s32_38 = 0;
            object2->s32_3c = 0;
            aux_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
            result = FUN_10c2_00301788(object2, GT_LOAD_P(Arg2Object_2bdea6, frame.slot_88), GT_LOAD_P(Arg2Object_2bdea6, frame.slot_50));
            state = item_ptr->s16_52;
          }
          if (state < 0)
            break;
          item_ptr = (LocalView_p2r9g_b12_00_00303acc_tmp5 *) (((u8 *) GT_LOAD_P(void, record_ptr->voidptr_0)) + (state * 0x54));
        }

        if (object_ptr->s16_6 < 0)
          break;
      }

    }
    GT_STORE_P(frame.slot_84 , (void *) GT_LOAD_P(Arg2Object_2bdea6, frame.slot_88));
    state = FUN_00442d74(GT_LOAD_P(Arg2Object_2bdea6, frame.slot_88), &frame.slot_90, object2);
    GT_STORE_P(frame.slot_88 , 0);
    if ((-1) < state)
    {
      GT_STORE_P(frame.slot_88 , (void *) (GT_LOAD_P(void, GT_LOAD_P(Arg2Object_2bdea6, frame.slot_8c)->voidptr_0) + (state * 0xf0)));
    }
  }
  while (1);
}
