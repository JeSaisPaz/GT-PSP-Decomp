/* GT PSP EBOOT 0x003ed5d4 - leaf helper */
#include "p2r9g_b15_00.h"
#include "../include/gt_fpu.h"
void fn_str_vector_m_insert_aux_003ed5d4(Arg0Object_0768de *object, Arg2Object_0e669a *object2, Arg2Object_0e669a *object3)
{
  Frame_003ed5d4 frame;
  u32 *aux_ptr;
  u32 state;
  LocalView_p2r9g_b15_00_003ed5d4_ptr2 *object_ptr;
  u8 *cursor;
  u32 *temp_ptr;
  u32 status;
  void *call_ptr;
  void *data_ptr;
  float value_f;
  float scale_f;
  void *work_ptr;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003ed5d4_ptr2, object->ptr_4);
  if (object_ptr != GT_LOAD_P(void, object->voidptr_8))
  {
    cursor = 0;
    if (object_ptr != 0)
    {
      object_ptr->f32_0 = GenBitsF32((u32) ((u32 *) object_ptr)[-2]);
      object_ptr->f32_4 = GenBitsF32((u32) ((u32 *) object_ptr)[-1]);
      cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003ed5d4_ptr2, object->ptr_4);
    }
    object_ptr = (void *) (cursor + (-8));
    GT_STORE_P(object->ptr_4 , (void *) (cursor + 8));
    call_ptr = (void *) ((__INTPTR_TYPE__) ((((u8 *) object_ptr) - ((u8 *) object2)) >> 3));
    value_f = object3->f32_4;
    scale_f = object3->f32_0;
    if (call_ptr != 0)
    {
      temp_ptr = (void *) (cursor + (-0x10));
      cursor = 0;
      do
      {
        cursor = cursor + 1;
        object_ptr->f32_0 = gt_fpu_from_bits(*temp_ptr);
        aux_ptr = (u32 *) (((u8 *) temp_ptr) + 4);
        temp_ptr = (u32 *) (((u8 *) temp_ptr) + (-8));
        object_ptr->f32_4 = gt_fpu_from_bits(*aux_ptr);
        object_ptr = ((void *) object_ptr) + (-8);
      }
      while (call_ptr != cursor);
    }
    object2->f32_4 = value_f;
    object2->f32_0 = scale_f;
    return;
  }
  state = (((u8 *) object_ptr) - ((u8 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003ed5d4_ptr2, object->ptr_0))) >> 3;
  if (state == 0x1fffffff)
  {
    state = FUN_73c9_00356ddc(gen_str_004a03e0);
  }
  status = 1;
  if (state != 0)
  {
    status = state << 1;
    cursor = (u8 *) ((__INTPTR_TYPE__) (-8));
    if (status < state)
      goto label_1;
  }
  cursor = (u8 *) ((__INTPTR_TYPE__) (status << 3));
  label_1:
  call_ptr = (void *) fn_str_pdi_ablock_dcd8_00331840(0x10, cursor);

  object_ptr = (void *) FUN_003ed14c(GT_LOAD_P(LocalView_p2r9g_b15_00_003ed5d4_ptr2, object->ptr_0), object2, call_ptr, frame.slot_2e);
  if (object_ptr == 0)
  {
    data_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003ed5d4_ptr2, object->ptr_4);
  }
  else
  {
    object_ptr->f32_0 = object3->f32_0;
    object_ptr->f32_4 = object3->f32_4;
    data_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003ed5d4_ptr2, object->ptr_4);
  }
  work_ptr = (void *) FUN_003ed14c(object2, data_ptr, ((void *) object_ptr) + 8, &frame.slot_2f);
  FUN_e505_003ed070(GT_LOAD_P(LocalView_p2r9g_b15_00_003ed5d4_ptr2, object->ptr_0), GT_LOAD_P(LocalView_p2r9g_b15_00_003ed5d4_ptr2, object->ptr_4), &frame.slot_30);
  if (GT_LOAD_P(LocalView_p2r9g_b15_00_003ed5d4_ptr2, object->ptr_0) != 0)
  {
    FUN_5ca4_fix386d13_00331254(GT_LOAD_P(LocalView_p2r9g_b15_00_003ed5d4_ptr2, object->ptr_0));
  }
  GT_STORE_P(object->ptr_8 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) call_ptr) + (u32) (__UINTPTR_TYPE__) cursor))));
  GT_STORE_P(object->ptr_4 , (void *) work_ptr);
  GT_STORE_P(object->ptr_0 , (void *) call_ptr);
  return;
}
