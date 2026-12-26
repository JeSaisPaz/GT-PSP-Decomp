/* GT PSP EBOOT 0x003a42a8 - leaf helper */
#include "p2r9g_b14_00.h"
void fn_str_vector_m_fill_insert_003a42a8(Arg0Object_dc90c4 *object, void *value2, void *value3, Arg3Object_b71a39 *object4)
{
  Frame_003a42a8 frame;
  u32 *aux_ptr;
  void *temp_ptr;
  s32 offset;
  void *cursor;
  u32 *scan_ptr;
  void *call_ptr;
  LocalView_p2r9g_b14_00_003a42a8_ptr3 *object_ptr;
  u32 *walk_ptr;
  LocalView_p2r9g_b14_00_003a42a8_tmp5 *item_ptr;
  LocalView_p2r9g_b14_00_003a42a8_ptr5 *node_ptr;
  void *offset_ptr;
  u32 *position_ptr;
  u8 *value2_bytes = (u8 *) value2;
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_40)[0], (void *) value3);
  if (value3 == 0)
  {
    return;
  }
  scan_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
  if (((u32) ((__UINTPTR_TYPE__) value3)) <= ((u32) ((GT_LOAD_P(u8, object->ptr_8) - ((u8 *) scan_ptr)) >> 3)))
  {
    GT_STORE_P(frame.slot_50 , (void *) GT_LOAD_P(u8, object4->ptr_4));
    frame.slot_54 = object4->u32_0;
    if (GT_LOAD_P(LocalView_p2r9g_b14_00_003a42a8_tmp5, frame.slot_50) != 0)
    {
      GT_LOAD_P(LocalView_p2r9g_b14_00_003a42a8_tmp5, frame.slot_50)->s32_4 = GT_LOAD_P(LocalView_p2r9g_b14_00_003a42a8_tmp5, frame.slot_50)->s32_4 + 1;
      scan_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
    }
    cursor = (void *) ((__INTPTR_TYPE__) ((((u8 *) scan_ptr) - value2_bytes) >> 3));
    if (value3 < cursor)
    {
      FUN_003a4164((u32 *) (((u8 *) scan_ptr) + ((((s32) ((__INTPTR_TYPE__) value3)) * (-2)) * 4)), scan_ptr, scan_ptr, frame.slot_5a);
      call_ptr = (void *) ((__INTPTR_TYPE__) (((((u8 *) scan_ptr) + ((s32) ((((u32 *) frame.slot_40)[0] * (-2)) * 4))) - value2_bytes) >> 3));
      GT_STORE_P(object->ptr_4 , (void *) (GT_LOAD_P(void, object->voidptr_4) + (((u32 *) frame.slot_40)[0] * 8)));
      if (call_ptr != 0)
      {
        offset_ptr = 0;
        walk_ptr = (u32 *) (((u8 *) scan_ptr) + ((s32) ((((u32 *) frame.slot_40)[0] * (-2)) * 4)));
        do
        {
          scan_ptr[-2] = walk_ptr[-2];
          item_ptr = (LocalView_p2r9g_b14_00_003a42a8_tmp5 *) ((__INTPTR_TYPE__) walk_ptr[-1]);
          node_ptr = (LocalView_p2r9g_b14_00_003a42a8_ptr5 *) (((u8 *) scan_ptr) + (-4));
          if (((u32) ((__UINTPTR_TYPE__) item_ptr)) != scan_ptr[-1])
          {
            if (item_ptr == 0)
            {
              object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a42a8_tmp5, node_ptr->ptr_0);
            }
            else
            {
              item_ptr->s32_4 = item_ptr->s32_4 + 1;
              object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a42a8_tmp5, node_ptr->ptr_0);
            }
            if (object_ptr == 0)
            {
              label_1:
              GT_STORE_P(node_ptr->ptr_0 , (void *) item_ptr);

            }
            else
            {
              offset = object_ptr->s32_4;
              object_ptr->s32_4 = offset + (-1);
              if (offset == 1)
              {
                GT_LOAD_FN(Vcall_003a42a8_1, GT_LOAD_P(Vtable_003a42a8_ptr3, object_ptr->ptr_0)->ptr_8)(object_ptr);
                offset = object_ptr->s32_8;
                object_ptr->s32_8 = offset + (-1);
                if (offset == 1)
                {
                  GT_LOAD_FN(Vcall_003a42a8_1, GT_LOAD_P(Vtable_003a42a8_ptr3, object_ptr->ptr_0)->ptr_c)(object_ptr);
                  goto label_1;
                }
                GT_STORE_P(node_ptr->ptr_0 , (void *) item_ptr);
              }
              else
              {
                GT_STORE_P(node_ptr->ptr_0 , (void *) item_ptr);
              }
            }
          }
          offset_ptr = offset_ptr + 1;
          scan_ptr = (u32 *) (((u8 *) scan_ptr) + (-8));
          walk_ptr = (u32 *) (((u8 *) walk_ptr) + (-8));
        }
        while (call_ptr != offset_ptr);
      }
      FUN_003a3770(value2, (void *) (value2_bytes + (((u32 *) frame.slot_40)[0] * 8)), &frame.slot_54);
    }
    else
    {
      FUN_003a4024(scan_ptr, ((u8 *) value3) - ((u8 *) cursor), &frame.slot_54, &frame.slot_5b);
      call_ptr = GT_LOAD_P(void, object->voidptr_4) + (((s32) (((u32 *) frame.slot_40)[0] - ((s32) ((__INTPTR_TYPE__) cursor)))) * 8);
      GT_STORE_P(object->ptr_4 , (void *) call_ptr);
      FUN_003a4074(value2, scan_ptr, call_ptr, &frame.slot_5c);
      GT_STORE_P(object->ptr_4 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, object->voidptr_4)) + (u32) (((s32) ((__INTPTR_TYPE__) cursor)) * 8)));
      FUN_003a3770(value2, scan_ptr, &frame.slot_54);
    }
    FUN_000835cc(&frame.slot_54);
    return;
  }
  call_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
  cursor = (void *) ((__INTPTR_TYPE__) ((((u8 *) scan_ptr) - ((u8 *) call_ptr)) >> 3));
  frame.slot_58 = (u32) ((__UINTPTR_TYPE__) cursor);
  if ((0x1fffffff - ((s32) ((__INTPTR_TYPE__) cursor))) < ((u32) ((__UINTPTR_TYPE__) value3)))
  {
    FUN_1eba_00356ddc(gen_str_0049c718);
  }
  aux_ptr = (void *) frame.slot_40;
  if (value3 <= cursor)
  {
    aux_ptr = &frame.slot_58;
  }
  temp_ptr = cursor + (*aux_ptr);
  offset_ptr = (void *) ((__INTPTR_TYPE__) (-8));
  if (cursor <= temp_ptr)
  {
    offset_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) temp_ptr)) * 8));
    item_ptr = 0;
    if (temp_ptr == 0)
      goto label_2;
  }
  item_ptr = (void *) FUN_00331da0(offset_ptr);
  call_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
  label_2:
  position_ptr = (void *) FUN_003a4114(call_ptr, value2, item_ptr, &frame.slot_5d);

  FUN_fix61c1ca_003a40c4(position_ptr, ((u32 *) frame.slot_40)[0], object4, &frame.slot_5e);
  position_ptr = (void *) FUN_003a4114(value2, GT_LOAD_P(void, object->voidptr_4), (void *) (((u8 *) position_ptr) + (((u32 *) frame.slot_40)[0] * 8)), &frame.slot_5f);
  FUN_6377_0038a5d8(object->s32_0, (void *) ((__INTPTR_TYPE__) object->s32_4), &frame.slot_60);
  if (object->s32_0 != 0)
  {
    FUN_af41_00331254(*((u32 *) (((u8 *) object) + 0x0)));
  }
  GT_STORE_P(object->ptr_8 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) item_ptr) + (u32) (__UINTPTR_TYPE__) offset_ptr))));
  GT_STORE_P(object->ptr_4 , (void *) position_ptr);
  GT_STORE_P(object->ptr_0 , (void *) ((void *) item_ptr));
  return;
}
