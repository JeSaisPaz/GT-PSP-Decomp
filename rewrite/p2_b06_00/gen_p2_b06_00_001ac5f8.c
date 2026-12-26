/* GT PSP EBOOT 0x001ac5f8 - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001ac5f8(Arg0Object_736638 *value, s32 value2)
{
  LocalView_p2_b06_00_001ac5f8_tmp *object_ptr;
  void *aux_ptr;
  LocalView_p2_b06_00_001ac5f8_ptr *item_ptr;
  FUN_003304e0(gen_arru8_004f0acc);
  item_ptr = (void *) (&value->ptr_44);
  if (((GT_LOAD_P(LocalView_p2_b06_00_001ac5f8_ptr, value->ptr_44) != 0) && (GT_LOAD_P(LocalView_p2_b06_00_001ac5f8_ptr, value->ptr_44)->s32_4 != 0)) && ((object_ptr = GT_LOAD_P(void, item_ptr->voidptr_0), object_ptr != 0)))
  {
    aux_ptr = 0;
    if (object_ptr->s32_4 != 0)
    {
      aux_ptr = object_ptr;
    }
    FUN_00164e00(aux_ptr, 0);
  }
  if (value2 != 0)
  {
    FUN_579e_00164e00(value2, 1);
    FUN_00257a08(value2);
  }
  if (item_ptr->s32_0 == 0)
  {
    item_ptr->s32_0 = value2;
  }
  else
  {
    FUN_00257930(GT_LOAD_P(LocalView_p2_b06_00_001ac5f8_ptr, value->ptr_44));
    item_ptr->s32_0 = value2;
  }
  FUN_0033057c(gen_arru8_004f0acc);
  return;
}
