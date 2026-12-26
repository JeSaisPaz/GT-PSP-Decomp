/* GT PSP EBOOT 0x003ed768 - leaf helper */
#include "p2r9g_b15_00.h"
void fn_str_vector_m_fill_insert_003ed768(Arg0Object_9fe6da *object, void *value2, void *value3, Arg3Object_0e669a *object4)
{
  Frame_003ed768 frame;
  u32 *cursor;
  u32 *aux_ptr;
  void *scan_ptr;
  void *walk_ptr;
  void *temp_ptr;
  u32 offset;
  u32 *offset_ptr;
  u8 *value2_bytes = (u8 *) value2;
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_30)[0], (void *) value3);
  if (value3 != 0)
  {
    offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
    if (((u32) ((((u8 *) GT_LOAD_P(void, object->voidptr_8)) - ((u8 *) offset_ptr)) >> 3)) < ((u32) ((__UINTPTR_TYPE__) value3)))
    {
      offset = (((u8 *) offset_ptr) - ((u8 *) GT_LOAD_P(void, object->voidptr_0))) >> 3;
      frame.slot_48 = offset;
      if ((0x1fffffff - offset) < ((u32) ((__UINTPTR_TYPE__) value3)))
      {
        FUN_00356ddc(gen_str_004a03c8);
      }
      aux_ptr = (void *) frame.slot_30;
      if (((u32) ((__UINTPTR_TYPE__) value3)) <= offset)
      {
        aux_ptr = &frame.slot_48;
      }
      temp_ptr = (void *) ((__INTPTR_TYPE__) (-8));
      if (offset <= (offset + (*aux_ptr)))
      {
        temp_ptr = (void *) ((__INTPTR_TYPE__) ((offset + (*aux_ptr)) * 8));
      }
      scan_ptr = (void *) fn_str_pdi_ablock_dcd8_00331840(0x10, temp_ptr);
      walk_ptr = (void *) FUN_003ed14c(GT_LOAD_P(void, object->voidptr_0), value2, scan_ptr, &frame.slot_4d);
      FUN_fix61c1ca_003ed11c(walk_ptr, ((u32 *) frame.slot_30)[0], object4, &frame.slot_4e);
      walk_ptr = (void *) FUN_003ed14c(value2, GT_LOAD_P(void, object->voidptr_4), (((u32 *) frame.slot_30)[0] * 8) + walk_ptr, &frame.slot_4f);
      FUN_003ecbf0((void *) ((__INTPTR_TYPE__) object->s32_0), (void *) ((__INTPTR_TYPE__) object->s32_4), &frame.slot_50);
      if (object->s32_0 != 0)
      {
        FUN_5ca4_00331254(object->s32_0);
      }
      GT_STORE_P(object->ptr_8 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) scan_ptr) + (u32) (__UINTPTR_TYPE__) temp_ptr))));
      GT_STORE_P(object->ptr_4 , (void *) walk_ptr);
      GT_STORE_P(object->ptr_0 , (void *) scan_ptr);
    }
    else
    {
      frame.slot_40 = object4->f32_4;
      frame.slot_44 = object4->f32_0;
      offset = (((u8 *) offset_ptr) - value2_bytes) >> 3;
      if (((u32) ((__UINTPTR_TYPE__) value3)) < offset)
      {
        FUN_003ecc9c((u32 *) (((u8 *) offset_ptr) + ((((s32) ((__INTPTR_TYPE__) value3)) * (-2)) * 4)), offset_ptr, offset_ptr, frame.slot_4a);
        temp_ptr = (void *) ((__INTPTR_TYPE__) (((((u8 *) offset_ptr) + ((s32) ((((u32 *) frame.slot_30)[0] * (-2)) * 4))) - value2_bytes) >> 3));
        GT_STORE_P(object->ptr_4 , (void *) (GT_LOAD_P(void, object->voidptr_4) + (((u32 *) frame.slot_30)[0] * 8)));
        if (temp_ptr != 0)
        {
          scan_ptr = 0;
          cursor = (u32 *) (((u8 *) offset_ptr) + ((s32) ((((u32 *) frame.slot_30)[0] * (-2)) * 4)));
          do
          {
            scan_ptr = scan_ptr + 1;
            offset_ptr[-2] = cursor[-2];
            offset_ptr[-1] = cursor[-1];
            offset_ptr = (u32 *) (((u8 *) offset_ptr) + (-8));
            cursor = (u32 *) (((u8 *) cursor) + (-8));
          }
          while (temp_ptr != scan_ptr);
        }
        FUN_fix131b31_003ecda0(value2, (void *) (value2_bytes + (((u32 *) frame.slot_30)[0] * 8)), &frame.slot_44);
      }
      else
      {
        FUN_fix61c1ca_003ece04(offset_ptr, ((u8 *) value3) - offset, &frame.slot_44, &frame.slot_4b);
        temp_ptr = GT_LOAD_P(void, object->voidptr_4) + ((s32) ((((u32 *) frame.slot_30)[0] - offset) * 8));
        GT_STORE_P(object->ptr_4 , (void *) temp_ptr);
        FUN_003ecdcc(value2, offset_ptr, temp_ptr, &frame.slot_4c);
        object->s32_4 = object->s32_4 + (offset * 8);
        FUN_fix131b31_003ecda0(value2, offset_ptr, &frame.slot_44);
      }
    }
  }
  return;
}
