/* GT PSP EBOOT 0x00418fd0 - leaf helper */
#include "p2r9g_b16_00.h"
u64 p2r9g_p2r9g_b16_00_00418fd0(Arg0Object_a12f66 *value, Arg1Object_64f0c0 *object2)
{
  Frame_00418fd0 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  s32 state;
  LocalView_p2r9g_b16_00_00418fd0_tmp2 *object_ptr;
  u8 word;
  void *aux_ptr;
  void *temp_ptr;
  aux_ptr = ((void *) value) + 4;
  if (value->s32_8 == 0)
  {
    label_1:
    if (aux_ptr != GT_LOAD_P(void, value->voidptr_c))
    {
      object_ptr = (void *) FUN_0035b174(aux_ptr);
      goto label_2;
    }

  }
  else
  {
    temp_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b16_00_NestedView_00418fd0_1, object2->ptr_0)->voidptr_0);
    object_ptr = (void *) GT_LOAD_P(void, value->voidptr_8);
    while (1)
    {
      state = FUN_00331fd8(temp_ptr, GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b16_00_NestedView_00418fd0_1, object_ptr->ptr_10)->voidptr_0));
      if (state < 0)
      {
        aux_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
      }
      else
      {
        aux_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_c);
      }
      if (aux_ptr == 0)
        break;
      object_ptr = aux_ptr;
    }

    aux_ptr = object_ptr;
    if (state < 0)
      goto label_1;
    label_2:
    state = FUN_f2f9_00331fd8(GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b16_00_NestedView_00418fd0_1, object_ptr->ptr_10)->voidptr_0), GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b16_00_NestedView_00418fd0_1, object2->ptr_0)->voidptr_0));

    word = 0;
    if ((-1) < state)
      goto label_3;
  }
  object_ptr = (void *) FUN_00418f0c(value, 0, aux_ptr, object2);
  word = 1;
  label_3:
  frame.slot_2c = (((u32) (((u32) GenLoadLE(&frame.slot_2c, 1, 3)) & 16777215)) << 8) | (((u32) word) & 255);

  return (((u64) frame.slot_2c) << 32) | ((u32) ((__UINTPTR_TYPE__) object_ptr));
}
