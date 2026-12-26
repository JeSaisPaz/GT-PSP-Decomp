/* GT PSP EBOOT 0x003f6a94 - leaf helper */
#include "p2r9g_b15_00.h"
void fn_str_vector_m_insert_aux_003f6a94(Arg0Object_e79bb0 *object, u32 *object2, u32 *object3)
{
  Frame_003f6a94 frame;
  u32 state;
  s32 offset;
  void *aux_ptr;
  u32 *cursor;
  void *scan_ptr;
  u32 status;
  s32 delta;
  u32 word;
  cursor = (void *) GT_LOAD_P(void, object->voidptr_4);
  if (cursor != GT_LOAD_P(void, object->voidptr_8))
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
    GT_STORE_P(object->ptr_4 , (void *) (scan_ptr + 4));
    word = *object3;
    FUN_1eba_fix2b9910_00375bac(((u8 *) scan_ptr) - ((((u8 *) (scan_ptr + (-4))) - ((u8 *) object2)) & 0xfffffffcU), object2, ((((u8 *) (scan_ptr + (-4))) - ((u8 *) object2)) & 0xfffffffcU));
    *object2 = word;
    return;
  }
  state = (((s32) ((__INTPTR_TYPE__) cursor)) - object->s32_0) >> 2;
  if (state == 0x3fffffff)
  {
    state = FUN_73c9_00356ddc(gen_str_004a1140);
  }
  status = 1;
  if (state != 0)
  {
    status = state << 1;
    scan_ptr = (void *) ((__INTPTR_TYPE__) (-4));
    if (status < state)
      goto label_1;
  }
  scan_ptr = (void *) ((__INTPTR_TYPE__) (status << 2));
  label_1:
  offset = FUN_23e6_00257c20(scan_ptr, 4);

  cursor = (void *) FUN_fix32c528_003f50d4(GT_LOAD_P(void, object->voidptr_0), object2, offset, frame.slot_2e);
  if (cursor != 0)
  {
    *cursor = *object3;
  }
  aux_ptr = (void *) FUN_9ca3_003f50d4(object2, GT_LOAD_P(void, object->voidptr_4), (u32 *) (((u8 *) cursor) + 4), &frame.slot_2f);
  FUN_003f5044(object->s32_0, (void *) ((__INTPTR_TYPE__) object->s32_4), &frame.slot_30);
  delta = object->s32_0;
  if (delta != 0)
  {
    thunk_FUN_38c7_00331254(delta, ((((s32) ((__INTPTR_TYPE__) object->s32_8)) - delta) >> 2) << 2, 4);
  }
  GT_STORE_P(object->ptr_8 , (void *) (offset + scan_ptr));
  GT_STORE_P(object->ptr_4 , (void *) aux_ptr);
  object->s32_0 = offset;
  return;
}
