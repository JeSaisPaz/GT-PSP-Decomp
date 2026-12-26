/* GT PSP EBOOT 0x003a46f4 - leaf helper */
#include "p2r9g_b14_00.h"
void fn_str_vector_m_fill_insert_003a46f4(Arg0Object_23bec7 *object, void *value2, void *value3, Arg3Object_7cdaae *object4)
{
  Frame_003a46f4 frame;
  u32 *aux_ptr;
  void *temp_ptr;
  s32 offset;
  void *cursor;
  u32 *scan_ptr;
  void *walk_ptr;
  LocalView_p2r9g_b14_00_003a46f4_ptr3 *object_ptr;
  u32 *offset_ptr;
  LocalView_p2r9g_b14_00_003a46f4_tmp5 *item_ptr;
  LocalView_p2r9g_b14_00_003a46f4_ptr5 *node_ptr;
  void *position_ptr;
  u8 *value2_bytes = (u8 *) value2;
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_40)[0], (void *) value3);
  if (value3 == 0)
  {
    return;
  }
  scan_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
  if (((u32) ((__UINTPTR_TYPE__) value3)) <= ((u32) ((GT_LOAD_P(u8, object->ptr_8) - ((u8 *) scan_ptr)) >> 3)))
  {
    GT_STORE_P(frame.slot_50 , (void *) GT_LOAD_P(void, object4->voidptr_4));
    frame.slot_54 = object4->u32_0;
    if (GT_LOAD_P(LocalView_p2r9g_b14_00_003a46f4_ptr5, frame.slot_50) != 0)
    {
      ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a46f4_ptr5, frame.slot_50))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a46f4_ptr5, frame.slot_50))[1] + 1;
      scan_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
    }
    cursor = (void *) ((__INTPTR_TYPE__) ((((u8 *) scan_ptr) - value2_bytes) >> 3));
    if (value3 < cursor)
    {
      FUN_003a3fd4((u32 *) (((u8 *) scan_ptr) + ((((s32) ((__INTPTR_TYPE__) value3)) * (-2)) * 4)), scan_ptr, scan_ptr, frame.slot_5a);
      walk_ptr = (void *) ((__INTPTR_TYPE__) (((((u8 *) scan_ptr) + ((s32) ((((u32 *) frame.slot_40)[0] * (-2)) * 4))) - value2_bytes) >> 3));
      GT_STORE_P(object->ptr_4 , (void *) (GT_LOAD_P(void, object->voidptr_4) + (((u32 *) frame.slot_40)[0] * 8)));
      if (walk_ptr != 0)
      {
        position_ptr = 0;
        offset_ptr = (u32 *) (((u8 *) scan_ptr) + ((s32) ((((u32 *) frame.slot_40)[0] * (-2)) * 4)));
        do
        {
          scan_ptr[-2] = offset_ptr[-2];
          item_ptr = (LocalView_p2r9g_b14_00_003a46f4_tmp5 *) ((__INTPTR_TYPE__) offset_ptr[-1]);
          node_ptr = (LocalView_p2r9g_b14_00_003a46f4_ptr5 *) (((u8 *) scan_ptr) + (-4));
          if (((u32) ((__UINTPTR_TYPE__) item_ptr)) != scan_ptr[-1])
          {
            if (item_ptr == 0)
            {
              object_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
            }
            else
            {
              item_ptr->s32_4 = item_ptr->s32_4 + 1;
              object_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
            }
            if (object_ptr == 0)
            {
              label_1:
              GT_STORE_P(node_ptr->ptr_0 , (Vtable_003a46f4_ptr5 *) item_ptr);

            }
            else
            {
              offset = object_ptr->s32_4;
              object_ptr->s32_4 = offset + (-1);
              if (offset == 1)
              {
                GT_LOAD_FN(Vcall_003a46f4_1, GT_LOAD_P(Vtable_003a46f4_ptr3, object_ptr->ptr_0)->ptr_8)(object_ptr);
                offset = object_ptr->s32_8;
                object_ptr->s32_8 = offset + (-1);
                if (offset == 1)
                {
                  GT_LOAD_FN(Vcall_003a46f4_1, GT_LOAD_P(Vtable_003a46f4_ptr3, object_ptr->ptr_0)->ptr_c)(object_ptr);
                  goto label_1;
                }
                GT_STORE_P(node_ptr->ptr_0 , (Vtable_003a46f4_ptr5 *) item_ptr);
              }
              else
              {
                GT_STORE_P(node_ptr->ptr_0 , (Vtable_003a46f4_ptr5 *) item_ptr);
              }
            }
          }
          position_ptr = position_ptr + 1;
          scan_ptr = (u32 *) (((u8 *) scan_ptr) + (-8));
          offset_ptr = (u32 *) (((u8 *) offset_ptr) + (-8));
        }
        while (walk_ptr != position_ptr);
      }
      FUN_003a3880(value2, (void *) (value2_bytes + (((u32 *) frame.slot_40)[0] * 8)), &frame.slot_54);
    }
    else
    {
      FUN_003a3e94(scan_ptr, ((u8 *) value3) - ((u8 *) cursor), &frame.slot_54, &frame.slot_5b);
      walk_ptr = GT_LOAD_P(void, object->voidptr_4) + (((s32) (((u32 *) frame.slot_40)[0] - ((s32) ((__INTPTR_TYPE__) cursor)))) * 8);
      GT_STORE_P(object->ptr_4 , (void *) walk_ptr);
      FUN_003a3ee4(value2, scan_ptr, walk_ptr, &frame.slot_5c);
      GT_STORE_P(object->ptr_4 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, object->voidptr_4)) + (u32) (((s32) ((__INTPTR_TYPE__) cursor)) * 8)));
      FUN_003a3880(value2, scan_ptr, &frame.slot_54);
    }
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a46f4_ptr5, frame.slot_50);
    if (GT_LOAD_P(LocalView_p2r9g_b14_00_003a46f4_ptr5, frame.slot_50) == 0)
    {
      return;
    }
    walk_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a46f4_ptr5, frame.slot_50))[1]);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a46f4_ptr5, frame.slot_50))[1], (void *) (walk_ptr + (-1)));
    if (walk_ptr != ((void *) ((__INTPTR_TYPE__) 1)))
    {
      return;
    }
    GT_LOAD_FN(Vcall_003a46f4_1, GT_LOAD_P(Vtable_003a46f4_obj1, ((LocalView_p2r9g_b14_00_003a46f4_obj1 *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a46f4_ptr5, frame.slot_50))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b14_00_003a46f4_ptr5, frame.slot_50));
    walk_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_8);
    GT_STORE_P(node_ptr->ptr_8 , (void *) (walk_ptr + (-1)));
    if (walk_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_003a46f4_1, GT_LOAD_P(Vtable_003a46f4_ptr5, node_ptr->ptr_0)->ptr_c)(node_ptr);
      return;
    }
    return;
  }
  walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
  cursor = (void *) ((__INTPTR_TYPE__) ((((u8 *) scan_ptr) - ((u8 *) walk_ptr)) >> 3));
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
  position_ptr = (void *) ((__INTPTR_TYPE__) (-8));
  if (cursor <= temp_ptr)
  {
    position_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) temp_ptr)) * 8));
    item_ptr = 0;
    if (temp_ptr == 0)
      goto label_2;
  }
  item_ptr = (void *) FUN_00331da0(position_ptr);
  walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
  label_2:
  walk_ptr = (void *) FUN_003a3f84(walk_ptr, value2, item_ptr, &frame.slot_5d);

  FUN_fix61c1ca_003a3f34(walk_ptr, ((u32 *) frame.slot_40)[0], object4, &frame.slot_5e);
  walk_ptr = (void *) FUN_003a3f84(value2, GT_LOAD_P(void, object->voidptr_4), walk_ptr + (((u32 *) frame.slot_40)[0] * 8), &frame.slot_5f);
  FUN_003a36b8(object->s32_0, (void *) ((__INTPTR_TYPE__) object->s32_4), &frame.slot_60);
  if (object->s32_0 != 0)
  {
    FUN_af41_00331254(*((u32 *) (((u8 *) object) + 0x0)));
  }
  GT_STORE_P(object->ptr_8 , (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) ((void *) item_ptr))) + ((u32) ((__UINTPTR_TYPE__) position_ptr)))));
  GT_STORE_P(object->ptr_4 , (void *) walk_ptr);
  GT_STORE_P(object->ptr_0 , (void *) ((void *) item_ptr));
  return;
}
