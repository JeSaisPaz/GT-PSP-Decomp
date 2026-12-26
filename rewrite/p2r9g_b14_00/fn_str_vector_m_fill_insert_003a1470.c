/* GT PSP EBOOT 0x003a1470 - leaf helper */
#include "p2r9g_b14_00.h"
void fn_str_vector_m_fill_insert_003a1470(Arg0Object_ee1a0e *object, void *value2, void *value3, u32 *object4)
{
  Frame_003a1470 frame;
  u32 *aux_ptr;
  void *temp_ptr;
  void *cursor;
  void *call_ptr;
  void *data_ptr;
  s32 offset;
  void *work_ptr;
  void *scan_ptr;
  void *state_ptr;
  u8 *value2_bytes = (u8 *) value2;
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_30)[0], (void *) value3);
  if (value3 == 0)
  {
    return;
  }
  data_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
  if (((u32) ((__UINTPTR_TYPE__) value3)) <= ((u32) ((GT_LOAD_P(u8, object->ptr_8) - ((u8 *) data_ptr)) >> 2)))
  {
    ((u32 *) frame.slot_38)[0] = *object4;
    cursor = (void *) ((__INTPTR_TYPE__) ((((u8 *) data_ptr) - value2_bytes) >> 2));
    if (value3 < cursor)
    {
      FUN_003a1264((void *) (((u8 *) data_ptr) + (((s32) ((__INTPTR_TYPE__) value3)) * (-4))), data_ptr, data_ptr, frame.slot_3a);
      GT_STORE_P(object->ptr_4 , (void *) (GT_LOAD_P(void, object->voidptr_4) + (((u32 *) frame.slot_30)[0] * 4)));
      FUN_6c6e_00375bac((void *) (((u8 *) data_ptr) - (((((u8 *) data_ptr) + ((s32) (((u32 *) frame.slot_30)[0] * (-4)))) - value2_bytes) & 0xfffffffc)), value2, (((((u8 *) data_ptr) + ((s32) (((u32 *) frame.slot_30)[0] * (-4)))) - value2_bytes) & 0xfffffffc));
      FUN_003a1240(value2, (void *) (value2_bytes + (((u32 *) frame.slot_30)[0] * 4)), frame.slot_38);
      return;
    }
    FUN_003a12e8(data_ptr, ((u8 *) value3) - ((u8 *) cursor), frame.slot_38, &frame.slot_3b);
    call_ptr = GT_LOAD_P(void, object->voidptr_4) + (((s32) (((u32 *) frame.slot_30)[0] - ((s32) ((__INTPTR_TYPE__) cursor)))) * 4);
    GT_STORE_P(object->ptr_4 , (void *) call_ptr);
    FUN_003a12b8(value2, data_ptr, call_ptr, &frame.slot_3c);
    GT_STORE_P(object->ptr_4 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, object->voidptr_4)) + (u32) (((s32) ((__INTPTR_TYPE__) cursor)) * 4)));
    FUN_003a1240(value2, data_ptr, frame.slot_38);
    return;
  }
  scan_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
  cursor = gt_ptr_from_u32((gt_u32_from_ptr((u8 *) data_ptr) - (u32) ((s32) ((__INTPTR_TYPE__) scan_ptr))) >> 2);
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_38)[0], (void *) cursor);
  if ((0x3fffffff - ((s32) ((__INTPTR_TYPE__) cursor))) < ((u32) ((__UINTPTR_TYPE__) value3)))
  {
    FUN_1eba_00356ddc(gen_str_0049c570);
  }
  aux_ptr = (void *) frame.slot_30;
  if (value3 <= cursor)
  {
    aux_ptr = (void *) frame.slot_38;
  }
  temp_ptr = cursor + (*aux_ptr);
  state_ptr = (void *) ((__INTPTR_TYPE__) (-4));
  if (cursor <= temp_ptr)
  {
    offset = 0;
    state_ptr = 0;
    if (temp_ptr == 0)
      goto label_1;
    state_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) temp_ptr)) * 4));
  }
  offset = FUN_73c9_00331da0(state_ptr);
  scan_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
  label_1:
  scan_ptr = (void *) FUN_6ca1_00396594(scan_ptr, value2, offset, &frame.slot_3d);

  FUN_fix61c1ca_003a1290(scan_ptr, ((u32 *) frame.slot_30)[0], object4, &frame.slot_3e);
  scan_ptr = (void *) FUN_9ca3_00396594(value2, GT_LOAD_P(void, object->voidptr_4), (((u32 *) frame.slot_30)[0] * 4) + scan_ptr, &frame.slot_3f);
  FUN_00396574(object->s32_0, (void *) ((__INTPTR_TYPE__) object->s32_4), &frame.slot_40);
  if (object->s32_0 != 0)
  {
    FUN_00331254(object->s32_0);
  }
  GT_STORE_P(object->ptr_8 , (void *) (((u8 *) state_ptr) + offset));
  GT_STORE_P(object->ptr_4 , (void *) scan_ptr);
  object->s32_0 = offset;
  return;
}
