/* GT PSP EBOOT 0x003ad3d4 - leaf helper */
#include "p2r9g_b14_01.h"
void fn_str_vector_m_insert_aux_003ad3d4(Arg0Object_fee938 *object, u32 *object2, u32 *object3)
{
  Frame_003ad3d4 frame;
  void *aux_ptr;
  u32 *cursor;
  void *scan_ptr;
  u32 state;
  u32 word;
  u32 status;
  u32 value;
  s32 offset;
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
    value = *object3;
    FUN_fix7dea33_00375bac(((u8 *) scan_ptr) - ((((u8 *) (scan_ptr + (-4))) - ((u8 *) object2)) & 0xfffffffcU), object2, (u32) (((((u8 *) (scan_ptr + (-4))) - ((u8 *) object2)) & 0xfffffffcU)));
    *object2 = value;
    return;
  }
  state = (((s32) ((__INTPTR_TYPE__) cursor)) - object->s32_0) >> 2;
  if (state == 0x3fffffff)
  {
    FUN_00356ddc(gen_str_0049ca30);
    state = 0x3fffffff;
  }
  status = 1;
  if (state == 0)
  {
    label_1:
    scan_ptr = (void *) ((__INTPTR_TYPE__) (status << 2));

  }
  else
  {
    status = state << 1;
    scan_ptr = (void *) ((__INTPTR_TYPE__) (-4));
    if (state <= status)
    {
      offset = 0;
      scan_ptr = 0;
      if (status == 0)
        goto label_2;
      goto label_1;
    }
  }
  offset = FUN_73c9_00331da0(scan_ptr);
  label_2:
  cursor = (void *) FUN_003ad3a4((u32 *) ((__INTPTR_TYPE__) object->s32_0), object2, (u32 *) ((__INTPTR_TYPE__) offset));

  if (cursor != 0)
  {
    *cursor = *object3;
  }
  aux_ptr = (void *) FUN_9ca3_003ad3a4(object2, GT_LOAD_P(void, object->voidptr_4), (u32 *) (((u8 *) cursor) + 4), frame.slot_2f);
  FUN_003ad314(object->s32_0, (void *) ((__INTPTR_TYPE__) object->s32_4), &frame.slot_30);
  if (object->s32_0 != 0)
  {
    FUN_00331254(object->s32_0);
  }
  GT_STORE_P(object->ptr_8 , (void *) (offset + scan_ptr));
  GT_STORE_P(object->ptr_4 , (void *) aux_ptr);
  object->s32_0 = offset;
  return;
}
