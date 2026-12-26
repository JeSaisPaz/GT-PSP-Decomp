/* GT PSP EBOOT 0x004246c4 - leaf helper */
#include "p2r5_b16_01.h"
void p2r5_p2r5_b16_01_004246c4(Arg0Object_0de77b *value, void *value2, void *value3)
{
  void *cursor;
  void *aux_ptr;
  void *temp_ptr;
  if ((GT_LOAD_P(void, value->voidptr_c) == value2) && ((aux_ptr = ((void *) value) + 4, value3 == aux_ptr)))
  {
    FUN_00424648(value, value->u32_8);
    GT_STORE_P(value->ptr_10 , aux_ptr);
    value->u32_14 = 0;
    GT_STORE_P(value->ptr_c , aux_ptr);
    value->u32_8 = 0;
  }
  else
  {
    while (value3 != value2)
    {
      temp_ptr = FUN_0035b100(value2);
      cursor = FUN_f7b7_0035b444(value2, ((void *) value) + 4);
      FUN_4202_002579ec(cursor + 0x14);
      FUN_4202_002579ec(cursor + 0x10);
      thunk_FUN_2d65_00257c54(cursor, 0x18, 4);
      value->s32_14 = value->s32_14 + (-1);
      value2 = temp_ptr;
    }

  }
  return;
}
