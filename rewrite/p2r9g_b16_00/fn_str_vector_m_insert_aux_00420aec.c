/* GT PSP EBOOT 0x00420aec - leaf helper */
#include "p2r9g_b16_00.h"
void fn_str_vector_m_insert_aux_00420aec(Arg0Object_9fe6da *object, u8 *object2, u8 *object3)
{
  Frame_00420aec frame;
  u8 word;
  void *aux_ptr;
  u8 *cursor;
  void *scan_ptr;
  s8 *temp_ptr;
  s8 *call_ptr;
  s32 offset;
  cursor = (void *) GT_LOAD_P(void, object->voidptr_4);
  if (cursor == GT_LOAD_P(void, object->voidptr_8))
  {
    call_ptr = (void *) (cursor + (-((s32) ((__INTPTR_TYPE__) object->s32_0))));
    if (call_ptr == ((s8 *) ((__INTPTR_TYPE__) 0xffffffff)))
    {
      call_ptr = (void *) gen_str_004ac9fc;
      FUN_af41_00356ddc(gt_u32_from_ptr(gen_str_004ac9fc));
    }
    if (call_ptr == 0)
    {
      temp_ptr = (s8 *) ((__INTPTR_TYPE__) 0x1);
    }
    else
    {
      temp_ptr = (s8 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) call_ptr)) << 1));
      if (temp_ptr < call_ptr)
      {
        temp_ptr = (s8 *) ((__INTPTR_TYPE__) 0xffffffff);
      }
    }
    scan_ptr = (void *) FUN_9d48_00257c20(temp_ptr, 4);
    cursor = (void *) FUN_00420a38(GT_LOAD_P(void, object->voidptr_0), object2, scan_ptr, frame.slot_2e);
    if (cursor != 0)
    {
      *cursor = *object3;
    }
    aux_ptr = (void *) FUN_00420a38(object2, GT_LOAD_P(void, object->voidptr_4), cursor + 1, &frame.slot_2f);
    FUN_00420a18((void *) ((__INTPTR_TYPE__) object->s32_0), (void *) ((__INTPTR_TYPE__) object->s32_4), &frame.slot_30);
    offset = object->s32_0;
    if (offset != 0)
    {
      thunk_FUN_00331254(offset, object->s32_8 - offset, 4);
    }
    GT_STORE_P(object->ptr_8 , (void *) (((u32) ((__UINTPTR_TYPE__) temp_ptr)) + scan_ptr));
    GT_STORE_P(object->ptr_4 , (void *) aux_ptr);
    GT_STORE_P(object->ptr_0 , (void *) scan_ptr);
  }
  else
  {
    if (cursor == 0)
    {
      scan_ptr = 0;
    }
    else
    {
      *cursor = cursor[-1];
      scan_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
    }
    GT_STORE_P(object->ptr_4 , (void *) (scan_ptr + 1));
    word = *object3;
    FUN_00375bac(object2 + 1, object2, (u32) ((((u8 *) scan_ptr) - 1) - ((u8 *) object2)));
    *object2 = word;
  }
  return;
}
