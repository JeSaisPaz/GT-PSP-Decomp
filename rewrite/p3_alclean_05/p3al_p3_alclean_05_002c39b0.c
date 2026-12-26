/* GT PSP EBOOT 0x002c39b0 - leaf helper */
#include "p3_alclean_05.h"
u32 p3al_p3_alclean_05_002c39b0(Arg0Object_cd63f9 *object, u32 value2)
{
  Frame_002c39b0 frame;
  u32 word;
  void *aux_ptr;
  LocalView_p3_alclean_05_002c39b0_ptr *object_ptr;
  s32 offset;
  u32 result;
  offset = 0;
  aux_ptr = GT_LOAD_P(void, gen_ptr_004fbd98);
  object_ptr = (void *) gen_arru32_004fbd90;
  while (1)
  {
    offset = offset + 1;
    FUN_00330888(aux_ptr);
    if (object_ptr->s8_d == '\0')
    {
      object_ptr->u8_d = 1;
      word = object->u32_0;
      object_ptr->u32_14 = object->u32_4;
      object_ptr->u32_10 = word;
      object_ptr->u32_18 = value2;
      FUN_00324c74(object_ptr->u32_4);
      word = object_ptr->u32_0;
      FUN_b73d_00330b24(aux_ptr);
      return word;
    }
    FUN_b73d_00330b24(aux_ptr);
    if (offset == 6)
      break;
    aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_24);
    object_ptr = ((void *) object_ptr) + 0x1c;
  }

  frame.slot_2c = 0x3000;
  frame.slot_30 = 0;
  result = FUN_0031792c(object, &frame.slot_30, value2, 0);
  return result;
}
