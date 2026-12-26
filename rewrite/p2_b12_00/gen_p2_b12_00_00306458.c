/* GT PSP EBOOT 0x00306458 - leaf helper */
#include "p2_b12_00.h"
LocalView_p2_b12_00_00306458_ptr *gen_p2_b12_00_00306458(Arg0Object_6668bd *object, s32 value2)
{
  u8 word;
  LocalView_p2_b12_00_00306458_tmp *object_ptr;
  void *aux_ptr;
  LocalView_p2_b12_00_00306458_ptr *item_ptr;
  FUN_003304e0(gen_arru8_005433e8);
  if (value2 == 0)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2_b12_00_00306458_ptr, object->ptr_0);
    value2 = gen_data_004dca24;
  }
  else
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2_b12_00_00306458_ptr, object->ptr_0);
  }
  item_ptr = GT_LOAD_P(LocalView_p2_b12_00_00306458_ptr, object_ptr->ptr_110);
  if (value2 == 5)
  {
    if (item_ptr != 0)
    {
      object_ptr = (void *) GT_LOAD_FN(Vcall_00306458_1, GT_LOAD_P(Vtable_00306458_ptr, item_ptr->ptr_0)->ptr_18)(item_ptr);
      if (object_ptr == ((void *) 5))
        goto label_1;
      goto label_2;
    }
  }
  else
  {
    label_2:
    word = item_ptr != 0;

    item_ptr = 0;
    if (word)
      goto label_1;
  }
  if (value2 == 5)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2_b12_00_00306458_ptr, object->ptr_0);
    aux_ptr = FUN_0035e344(0x20ce0);
    FUN_003411a0(aux_ptr);
    GT_STORE_P(object_ptr->ptr_110 , aux_ptr);
    item_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b12_00_00306458_ptr, object->ptr_0)->voidptr_110);
  }
  else
  {
    item_ptr = 0;
  }
  label_1:
  FUN_73c9_0033057c(gen_arru8_005433e8);

  return item_ptr;
}
