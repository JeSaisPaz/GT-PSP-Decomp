/* GT PSP EBOOT 0x00390000 - leaf helper */
#include "p2r9g_b14_00.h"
u64 p2r9g_p2r9g_b14_00_00390000(Arg0Object_a12f66 *value, s32 *object2)
{
  Frame_00390000 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  u8 word;
  void *aux_ptr;
  LocalView_p2r9g_b14_00_00390000_tmp2 *object_ptr;
  u8 data_word;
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
    object_ptr = (void *) GT_LOAD_P(void, value->voidptr_8);
    while (1)
    {
      word = (*object2) < object_ptr->s32_10;
      if (word)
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
    if (word)
      goto label_1;
    label_2:
    data_word = 0;

    if ((*object2) <= object_ptr->s32_10)
      goto label_3;
  }
  object_ptr = (void *) FUN_0038ff38(value, 0, aux_ptr, object2);
  data_word = 1;
  label_3:
  frame.slot_2c = (((u32) (((u32) GenLoadLE(&frame.slot_2c, 1, 3)) & 16777215)) << 8) | (((u32) data_word) & 255);

  return (((u64) frame.slot_2c) << 32) | ((u32) ((__UINTPTR_TYPE__) object_ptr));
}
