/* GT PSP EBOOT 0x003ab940 - leaf helper */
#include "p2r9g_b14_01.h"
u64 p2r9g_p2r9g_b14_01_003ab940(Arg0Object_a12f66 *value, Arg1Object_ca5ef5 *object2)
{
  Frame_003ab940 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  u8 word;
  u32 *aux_ptr;
  void *temp_ptr;
  LocalView_p2r9g_b14_01_003ab940_tmp2 *object_ptr;
  void *call_ptr;
  void *data_ptr;
  void *work_ptr;
  void *state_ptr;
  void *value_ptr;
  void *context_ptr;
  void *target;
  void *handle;
  state_ptr = ((void *) value) + 4;
  if (value->s32_8 == 0)
  {
    label_1:
    if (state_ptr != GT_LOAD_P(void, value->voidptr_c))
    {
      object_ptr = (void *) FUN_0035b174(state_ptr);
      goto label_2;
    }

  }
  else
  {
    state_ptr = (void *) GT_LOAD_P(u8, object2->ptr_0);
    object_ptr = (void *) GT_LOAD_P(void, value->voidptr_8);
    while (1)
    {
      context_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) state_ptr) + (-0xc))));
      GT_STORE_P(((GT_PTR32(void) *) frame.slot_3c)[0], (void *) context_ptr);
      target = GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(u8, object_ptr->ptr_10) + (-0xc))));
      frame.slot_40 = (u32) ((__UINTPTR_TYPE__) target);
      aux_ptr = (void *) frame.slot_3c;
      if (target < context_ptr)
      {
        aux_ptr = &frame.slot_40;
      }
      handle = (void *) FUN_00332170(state_ptr, GT_LOAD_P(u8, object_ptr->ptr_10), *aux_ptr);
      data_ptr = (void *) ((__INTPTR_TYPE__) (((u8 *) context_ptr) - ((u8 *) target)));
      if (handle != 0)
      {
        data_ptr = handle;
      }
      if (((s32) ((__UINTPTR_TYPE__) data_ptr)) < 0)
      {
        temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
      }
      else
      {
        temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_c);
      }
      if (temp_ptr == 0)
        break;
      object_ptr = temp_ptr;
    }

    state_ptr = object_ptr;
    if (((s32) ((__UINTPTR_TYPE__) data_ptr)) < 0)
      goto label_1;
    label_2:
    context_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(u8, object_ptr->ptr_10) + (-0xc))));

    frame.slot_40 = (u32) ((__UINTPTR_TYPE__) context_ptr);
    target = GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(u8, object2->ptr_0) + (-0xc))));
    GT_STORE_P(((GT_PTR32(void) *) frame.slot_3c)[0], (void *) target);
    aux_ptr = (void *) frame.slot_3c;
    if (context_ptr <= target)
    {
      aux_ptr = &frame.slot_40;
    }
    handle = (void *) FUN_00332170(GT_LOAD_P(u8, object_ptr->ptr_10), GT_LOAD_P(u8, object2->ptr_0), *aux_ptr);
    data_ptr = (void *) ((__INTPTR_TYPE__) (((u8 *) context_ptr) - ((u8 *) target)));
    if (handle != 0)
    {
      data_ptr = handle;
    }
    word = 0;
    if ((-1) < ((s32) ((__UINTPTR_TYPE__) data_ptr)))
      goto label_3;
  }
  object_ptr = (void *) FUN_003ab828(value, 0, state_ptr, object2);
  word = 1;
  label_3:
  frame.slot_34 = (((u32) (((u32) GenLoadLE(&frame.slot_34, 1, 3)) & 16777215)) << 8) | (((u32) word) & 255);

  return (((u64) frame.slot_34) << 32) | ((u32) ((__UINTPTR_TYPE__) object_ptr));
}
