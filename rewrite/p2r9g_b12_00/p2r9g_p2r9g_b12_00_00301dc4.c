/* GT PSP EBOOT 0x00301dc4 - leaf helper */
#include "p2r9g_b12_00.h"
void p2r9g_p2r9g_b12_00_00301dc4(Arg0Object_55ceaf *object, s32 value2, s32 value3)
{
  Frame_00301dc4 frame;
  void *aux_ptr;
  void *temp_ptr;
  void *call_ptr;
  u32 offset;
  u32 delta;
  LocalView_p2r9g_b12_00_00301dc4_ptr *object_ptr;
  LocalView_p2r9g_b12_00_00301dc4_ptr *item_ptr;
  s32 *data_ptr;
  void *work_ptr;
  void *state_ptr;
  void *value_ptr;
  object_ptr = ((void *) object) + 0xc;
  data_ptr = ((void *) object) + 0x24;
  item_ptr = ((void *) object) + 0x18;
  FUN_00447740(object);
  FUN_004477a0(object_ptr);
  FUN_00447800(item_ptr);
  FUN_00447860(data_ptr);
  value_ptr = (void *) ((__INTPTR_TYPE__) ((object->s32_4 - object->s32_0) >> 4));
  offset = value2 + 6;
  object->s32_30 = value3;
  if (offset < ((u32) (((s32) ((__INTPTR_TYPE__) value_ptr)) * (-0x49249249))))
  {
    FUN_00447284(object, (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_0)) + (offset * 0x70)), gt_ptr_from_u32(*((u32 *) (((u8 *) object) + 4))));
    call_ptr = (void *) GT_LOAD_P(void, object->voidptr_10);
  }
  else
  {
    fn_str_vector_m_fill_insert_004480a0(object, object->s32_4, offset + (((s32) ((__INTPTR_TYPE__) value_ptr)) * 0x49249249), frame.slot_90);
    call_ptr = (void *) GT_LOAD_P(void, object->voidptr_10);
  }
  aux_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) ((void *) (((u8 *) call_ptr) - object_ptr->s32_0)))) >> 3));
  delta = value3 + 2;
  if (delta < ((u32) (((s32) ((__INTPTR_TYPE__) aux_ptr)) * (-0x55555555))))
  {
    FUN_0044743c(object_ptr, (void *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_0)) + (delta * 0x18)), gt_ptr_from_u32(*((u32 *) (((u8 *) object_ptr) + 4))));
    call_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
  }
  else
  {
    fn_str_vector_m_fill_insert_00447d80(object_ptr, call_ptr, delta + (((s32) ((__INTPTR_TYPE__) aux_ptr)) * 0x55555555), frame.slot_a8);
    call_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
  }
  frame.slot_ae = 0;
  temp_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) ((void *) (((u8 *) call_ptr) - item_ptr->s32_0)))) >> 2));
  frame.slot_ac = 0;
  if (offset < ((u32) ((__UINTPTR_TYPE__) temp_ptr)))
  {
    FUN_00447174(item_ptr, (void *) (((u8 *) GT_LOAD_P(void, item_ptr->voidptr_0)) + (offset * 4)), call_ptr);
    call_ptr = (void *) GT_LOAD_P(void, object->voidptr_28);
  }
  else
  {
    fn_str_vector_m_fill_insert_fix75c3dc_00447b10(item_ptr, call_ptr, offset - ((s32) ((__INTPTR_TYPE__) temp_ptr)), &frame.slot_ae);
    call_ptr = (void *) GT_LOAD_P(void, object->voidptr_28);
  }
  work_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) ((void *) (((u8 *) call_ptr) - (*data_ptr))))) >> 1));
  frame.slot_b0 = 0;
  if (delta < ((u32) ((__UINTPTR_TYPE__) work_ptr)))
  {
    FUN_00445930(data_ptr, (*data_ptr) + (delta * 2), call_ptr);
  }
  else
  {
    fn_str_vector_m_fill_insert_fixd1333f_004478c0(data_ptr, call_ptr, delta - ((s32) ((__INTPTR_TYPE__) work_ptr)), &frame.slot_b0);
  }
  return;
}
