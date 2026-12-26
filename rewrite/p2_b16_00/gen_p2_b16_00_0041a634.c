/* GT PSP EBOOT 0x0041a634 - leaf helper */
#include "p2_b16_00.h"
void gen_p2_b16_00_0041a634(Arg0Object_9defbc *value)
{
  Frame_0041a634 frame;
  s32 offset;
  LocalView_p2_b16_00_0041a634_ptr *object_ptr;
  u32 *aux_ptr;
  if (value->u8_c == '\0')
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b16_00_0041a634_ptr, value->ptr_8);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004abb14);
      offset = 0;
    }
    else
    {
      (void) offset;
    }
    GT_LOAD_FN(Vcall_0041a634_1, GT_LOAD_P(Vtable_0041a634_ptr, object_ptr->ptr_0)->ptr_84)(&frame.slot_30, object_ptr, value->u32_10);
    if ((((void *) value) + 4) != (&frame.slot_30))
    {
      FUN_00257ad8(((void *) value) + 4, frame.slot_30);
    }
    FUN_002579ec(&frame.slot_30);
    offset = value->s32_10;
  }
  else
  {
    FUN_00294c1c(&frame.slot_24, 2);
    aux_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b16_00_NestedView_0041a634_1, frame.slot_24)->voidptr_14);
    FUN_00281b1c(&frame.slot_28, value->u32_10);
    if (aux_ptr != (&frame.slot_28))
    {
      FUN_00257ad8(aux_ptr, frame.slot_28);
    }
    FUN_002579ec(&frame.slot_28);
    object_ptr = GT_LOAD_P(LocalView_p2_b16_00_0041a634_ptr, value->ptr_8);
    aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b16_00_NestedView_0041a634_1, frame.slot_24)->voidptr_14)) + 4);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004abb14);
    }
    GT_LOAD_FN(Vcall_0041a634_1, GT_LOAD_P(Vtable_0041a634_ptr, object_ptr->ptr_0)->ptr_84)(&frame.slot_2c, object_ptr, value->u32_10);
    if (aux_ptr != (&frame.slot_2c))
    {
      FUN_00257ad8(aux_ptr, frame.slot_2c);
    }
    FUN_002579ec(&frame.slot_2c);
    if ((((void *) value) + 4) != (&frame.slot_24))
    {
      FUN_b3b3_00257ad8(((void *) value) + 4, GT_LOAD_P(LocalView_p2_b16_00_NestedView_0041a634_1, frame.slot_24));
    }
    FUN_002579ec(&frame.slot_24);
    offset = value->s32_10;
  }
  value->s32_10 = offset + 1;
  return;
}
