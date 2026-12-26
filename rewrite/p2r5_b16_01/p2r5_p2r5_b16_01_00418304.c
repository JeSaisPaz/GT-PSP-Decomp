/* GT PSP EBOOT 0x00418304 - leaf helper */
#include "p2r5_b16_01.h"
void p2r5_p2r5_b16_01_00418304(Arg0Object_0de77b *value, void *value2, void *value3)
{
  Frame_00418304 frame;
  LocalView_p2r5_b16_01_00418304_tmp *object_ptr;
  s32 state;
  u32 *aux_ptr;
  void *temp_ptr;
  if ((GT_LOAD_P(void, value->voidptr_c) == value2) && ((temp_ptr = ((void *) value) + 4, value3 == temp_ptr)))
  {
    FUN_00383ab0(value, value->u32_8);
    GT_STORE_P(value->ptr_10 , temp_ptr);
    value->u32_14 = 0;
    GT_STORE_P(value->ptr_c , temp_ptr);
    value->u32_8 = 0;
  }
  else
    if (value3 != value2)
  {
    do
    {
      temp_ptr = FUN_0035b100(value2);
      object_ptr = FUN_f7b7_0035b444(value2, ((void *) value) + 4);
      FUN_002579ec(((void *) object_ptr) + 0x14);
      aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_10)) + (-0xc));
      if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_10)) + (-4)), 0xffffffff), state < 1)))
      {
        FUN_0038142c(aux_ptr, frame.slot_40);
      }
      thunk_FUN_2d65_00257c54(object_ptr, 0x18, 4);
      value->s32_14 = value->s32_14 + (-1);
      value2 = temp_ptr;
    }
    while (value3 != temp_ptr);
  }
  return;
}
