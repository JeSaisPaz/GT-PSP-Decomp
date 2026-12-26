/* GT PSP EBOOT 0x003e8f40 - leaf helper */
#include "p2r9g_b15_00.h"
Arg0Object_fad4fc *p2r9g_p2r9g_b15_00_003e8f40(Arg0Object_fad4fc *object, Arg1Object_c58012 *object2)
{
  Frame_003e8f40 frame;
  u32 word;
  void *aux_ptr;
  u32 *cursor;
  u8 *scan_ptr;
  u32 *walk_ptr;
  s32 offset;
  void *offset_ptr;
  void *position_ptr;
  u8 *range_ptr;
  s32 delta;
  u32 value;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  if (((void *) object2) != object)
  {
    scan_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
    delta = object2->s32_4;
    range_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
    aux_ptr = (void *) ((__INTPTR_TYPE__) (((u32) (((s32) (delta - ((s32) ((__INTPTR_TYPE__) range_ptr)))) >> 4))));
    position_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) aux_ptr)) * (-0x55555555)));
    if (((u32) (((s32) ((u32) ((((u8 *) GT_LOAD_P(void, object->voidptr_8)) - ((u8 *) scan_ptr)) >> 4) * 0xaaaaaaabu)))) < ((u32) ((__UINTPTR_TYPE__) position_ptr)))
    {
      scan_ptr = (void *) fn_str_pdi_ablock_00331840(0x10, ((s32) ((__INTPTR_TYPE__) aux_ptr)) * 0x10);
      FUN_003e8eac(range_ptr, delta, scan_ptr, &frame.slot_30);
      FUN_003e1bc0(GT_LOAD_P(void, object->voidptr_0), GT_LOAD_P(void, object->voidptr_4), frame.slot_2d);
      if (object->s32_0 != 0)
      {
        FUN_5ca4_00331254(object->s32_0);
      }
      GT_STORE_P(object->ptr_8 , gt_ptr_from_u32(gt_u32_from_ptr(scan_ptr) + (u32) (((s32) ((__INTPTR_TYPE__) aux_ptr)) * 0x10)));
      GT_STORE_P(object->ptr_0 , (void *) scan_ptr);
    }
    else
    {
      offset = object->s32_4;
      offset_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((u32) (((u32) (((s32) (offset - ((s32) ((__INTPTR_TYPE__) scan_ptr)))) >> 4))) * 0xaaaaaaabu))));
      if (offset_ptr < position_ptr)
      {
        cursor = (void *) (range_ptr + 0x2c);
        if (0 < ((s32) ((__INTPTR_TYPE__) offset_ptr)))
        {
          walk_ptr = (void *) (scan_ptr + 0x2c);
          position_ptr = 0;
          do
          {
            data_word = cursor[-8];
            value = cursor[-7];
            word = cursor[-9];
            raw_word = cursor[-6];
            field_value = cursor[-5];
            bits = cursor[-4];
            walk_ptr[-10] = cursor[-10];
            position_ptr = position_ptr + 1;
            walk_ptr[-9] = word;
            walk_ptr[-8] = data_word;
            walk_ptr[-7] = value;
            walk_ptr[-6] = raw_word;
            walk_ptr[-5] = field_value;
            walk_ptr[-4] = bits;
            walk_ptr[-3] = cursor[-3];
            walk_ptr[-2] = cursor[-2];
            walk_ptr[-1] = cursor[-1];
            word = *cursor;
            cursor = (u32 *) (((u8 *) cursor) + 48);
            *walk_ptr = word;
            walk_ptr = (u32 *) (((u8 *) walk_ptr) + 48);
          }
          while (offset_ptr != position_ptr);
          range_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
          delta = object2->s32_4;
          scan_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
          offset = object->s32_4;
        }
        FUN_3f81_003e8eac(gt_ptr_from_u32(gt_u32_from_ptr(range_ptr) + (((u32) (offset - ((s32) ((__INTPTR_TYPE__) scan_ptr)))) & 0xfffffff0U)), delta, offset, &frame.slot_2f);
      }
      else
      {
        if (0 < ((s32) ((__INTPTR_TYPE__) position_ptr)))
        {
          walk_ptr = (void *) (scan_ptr + 0x2c);
          cursor = (void *) (range_ptr + 0x2c);
          offset_ptr = 0;
          do
          {
            data_word = cursor[-8];
            value = cursor[-7];
            word = cursor[-9];
            raw_word = cursor[-6];
            field_value = cursor[-5];
            bits = cursor[-4];
            walk_ptr[-10] = cursor[-10];
            offset_ptr = offset_ptr + 1;
            scan_ptr = scan_ptr + 0x30;
            walk_ptr[-9] = word;
            walk_ptr[-8] = data_word;
            walk_ptr[-7] = value;
            walk_ptr[-6] = raw_word;
            walk_ptr[-5] = field_value;
            walk_ptr[-4] = bits;
            walk_ptr[-3] = cursor[-3];
            walk_ptr[-2] = cursor[-2];
            walk_ptr[-1] = cursor[-1];
            word = *cursor;
            cursor = (u32 *) (((u8 *) cursor) + 48);
            *walk_ptr = word;
            walk_ptr = (u32 *) (((u8 *) walk_ptr) + 48);
          }
          while (position_ptr != offset_ptr);
          offset = object->s32_4;
        }
        FUN_003e18f0(scan_ptr, offset, &frame.slot_2e);
      }
    }
      GT_STORE_P(object->ptr_4 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, object->voidptr_0)) + (u32) (((s32) ((__INTPTR_TYPE__) aux_ptr)) * 0x10)));
  }
  return object;
}
