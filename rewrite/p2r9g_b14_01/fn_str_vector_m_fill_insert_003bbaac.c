/* GT PSP EBOOT 0x003bbaac - leaf helper */
#include "p2r9g_b14_01.h"
void fn_str_vector_m_fill_insert_003bbaac(Arg0Object_e3c1e2 *object, s32 value2, void *value3, Arg3Object_a353ab *value4)
{
  Frame_003bbaac frame;
  u32 *aux_ptr;
  u8 *cursor;
  void *temp_ptr;
  void *scan_ptr;
  void *walk_ptr;
  void *offset_ptr;
  u8 *position_ptr;
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_40)[0], (void *) value3);
  if (value3 == 0)
  {
    return;
  }
  if (((u32) ((__UINTPTR_TYPE__) value3)) <= ((u32) (((s32) ((u32) ((GT_LOAD_P(void, object->voidptr_8) - GT_LOAD_P(void, object->voidptr_4)) >> 2) * 0xcccccccdu)))))
  {
    FUN_0039032c(&frame.slot_60, value4);
    position_ptr = (void *) GT_LOAD_P(void, value4->voidptr_8);
    offset_ptr = 0;
    frame.slot_5c = 0;
    cursor = (u8 *) ((__INTPTR_TYPE__) (((u32) (((s32) (((s32) ((__INTPTR_TYPE__) position_ptr)) - value4->s32_4)) >> 4))));
    frame.slot_58 = 0;
    walk_ptr = 0;
    frame.slot_54 = 0;
    if (cursor != 0)
    {
      offset_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) << 4));
      walk_ptr = (void *) FUN_91c7_00331da0(offset_ptr);
      position_ptr = (void *) GT_LOAD_P(void, value4->voidptr_8);
    }
    frame.slot_54 = ((u32) ((__UINTPTR_TYPE__) walk_ptr)) + ((u32) ((__UINTPTR_TYPE__) offset_ptr));
    frame.slot_5c = (s32) ((__INTPTR_TYPE__) walk_ptr);
    frame.slot_58 = (s32) ((__INTPTR_TYPE__) walk_ptr);
    frame.slot_58 = FUN_fc5b_003bac68(value4->u32_4, position_ptr, walk_ptr, &frame.slot_6e);
    cursor = (void *) GT_LOAD_P(void, object->voidptr_4);
    walk_ptr = (void *) ((__INTPTR_TYPE__) (((u32) (((s32) (((s32) ((__INTPTR_TYPE__) cursor)) - value2)) >> 2))));
    frame.slot_50 = value4->u32_10;
    if (((u32) ((u32 *) frame.slot_40)[0]) < ((u32) (((s32) ((__INTPTR_TYPE__) walk_ptr)) * (-0x33333333))))
    {
      FUN_003bb7e8(cursor + ((s32) (((u32 *) frame.slot_40)[0] * (-0x14))), cursor, cursor, frame.slot_67);
      position_ptr = cursor + ((s32) (((u32 *) frame.slot_40)[0] * (-0x14)));
      walk_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((u32) (((u32) (((s32) (((s32) ((__INTPTR_TYPE__) position_ptr)) - value2)) >> 2))) * 0xcccccccdu))));
      GT_STORE_P(object->ptr_4 , (void *) (GT_LOAD_P(void, object->voidptr_4) + (((u32 *) frame.slot_40)[0] * 0x14)));
      if (walk_ptr != 0)
      {
        offset_ptr = 0;
        do
        {
          FUN_003917d8(cursor + (-0x14), position_ptr + (-0x14));
          FUN_003bacf0(cursor + (-0x10), position_ptr + (-0x10));
          offset_ptr = offset_ptr + 1;
          *((u32 *) (cursor + (-4))) = *((u32 *) (position_ptr + (-4)));
          position_ptr = position_ptr + (-0x14);
          cursor = cursor + (-0x14);
        }
        while (walk_ptr != offset_ptr);
      }
      FUN_003baed0(value2, value2 + (((u32 *) frame.slot_40)[0] * 0x14), &frame.slot_60);
    }
    else
    {
      FUN_fix61c1ca_003bb8cc(cursor, ((u32 *) frame.slot_40)[0] + (((s32) ((__INTPTR_TYPE__) walk_ptr)) * 0x33333333), &frame.slot_60, &frame.slot_68);
      position_ptr = GT_LOAD_P(void, object->voidptr_4) + ((((u32 *) frame.slot_40)[0] + (((s32) ((__INTPTR_TYPE__) walk_ptr)) * 0x33333333)) * 0x14);
      GT_STORE_P(object->ptr_4 , (void *) position_ptr);
      FUN_003bb9b8(value2, cursor, position_ptr, &frame.slot_69);
      GT_STORE_P(object->ptr_4 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, object->voidptr_4)) + (u32) (((s32) ((__INTPTR_TYPE__) walk_ptr)) * 4)));
      FUN_f34c_003baed0(value2, cursor, &frame.slot_60);
    }
    FUN_5f3d_003babe4(frame.slot_5c, frame.slot_58, &frame.slot_6f);
    if (frame.slot_5c != 0)
    {
      FUN_00331254((s32) ((__INTPTR_TYPE__) frame.slot_5c));
    }
    if ((GT_LOAD_P(u8, frame.slot_60) + (-0xc)) == gen_arru8_00571298)
    {
      return;
    }
    if (gt_gen_xadd_0035c804(GT_LOAD_P(u8, frame.slot_60) + (-4), 0xffffffff) < 1)
    {
      thunk_FUN_00331254(GT_LOAD_P(u8, frame.slot_60) + (-0xc), &frame.slot_70);
      return;
    }
    return;
  }
  walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
  cursor = (u8 *) ((__INTPTR_TYPE__) ((((u8 *) GT_LOAD_P(void, object->voidptr_4)) - ((u8 *) ((u8 *) walk_ptr))) >> 2));
  scan_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) cursor)) * (-0x33333333)));
  frame.slot_64 = (u32) ((__UINTPTR_TYPE__) scan_ptr);
  if (((((s32) ((__INTPTR_TYPE__) cursor)) * 0x33333333) + 0xcccccccU) < ((u32) ((__UINTPTR_TYPE__) value3)))
  {
    FUN_00356ddc(gen_str_0049cdc4);
  }
  aux_ptr = (void *) frame.slot_40;
  if (value3 <= scan_ptr)
  {
    aux_ptr = &frame.slot_64;
  }
  temp_ptr = scan_ptr + (*aux_ptr);
  cursor = (u8 *) ((__INTPTR_TYPE__) (-0x10));
  if (scan_ptr <= temp_ptr)
  {
    cursor = (u8 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) temp_ptr)) * 0x14));
    position_ptr = 0;
    if (temp_ptr == 0)
      goto label_1;
  }
  position_ptr = (void *) FUN_91c7_00331da0(cursor);
  walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
  label_1:
  walk_ptr = (void *) FUN_003bb640(walk_ptr, value2, position_ptr, &frame.slot_6a);

  FUN_fix61c1ca_003bb554(walk_ptr, ((u32 *) frame.slot_40)[0], value4, &frame.slot_6b);
  walk_ptr = (void *) FUN_8470_003bb640(value2, (void *) ((__INTPTR_TYPE__) object->s32_4), walk_ptr + (((u32 *) frame.slot_40)[0] * 0x14), &frame.slot_6c);
  FUN_003bb734(GT_LOAD_P(void, object->voidptr_0), GT_LOAD_P(void, object->voidptr_4), &frame.slot_6d);
  if (object->s32_0 != 0)
  {
    FUN_00331254(object->s32_0);
  }
  GT_STORE_P(object->ptr_8 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) position_ptr + (u32) (__UINTPTR_TYPE__) cursor))));
  GT_STORE_P(object->ptr_4 , (void *) walk_ptr);
  GT_STORE_P(object->ptr_0 , (void *) position_ptr);
  return;
}
