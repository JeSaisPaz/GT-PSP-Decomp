/* GT PSP EBOOT 0x000fc4e4 - leaf helper */
#include "p2_b03_00.h"
void fn_str_gtcourse_000fc4e4(s32 value, s32 value2)
{
  LocalView_p2_b03_00_000fc4e4_tmp *object_ptr;
  void *aux_ptr;
  if ((value == 1) && (value2 == 0xffff))
  {
    object_ptr = FUN_00397fc0();
    aux_ptr = FUN_00397f48();
    GT_STORE_P(object_ptr->ptr_8 , aux_ptr);
    GT_STORE_P(object_ptr->ptr_4 , gen_str_0049d264);
    object_ptr = FUN_00397ed0();
    aux_ptr = FUN_00397fc0();
    GT_STORE_P(object_ptr->ptr_8 , aux_ptr);
    GT_STORE_P(object_ptr->ptr_4 , gen_str_0049d270);
    object_ptr = FUN_003b5194();
    aux_ptr = FUN_00397f48();
    GT_STORE_P(object_ptr->ptr_8 , aux_ptr);
    GT_STORE_P(object_ptr->ptr_4 , gen_str_0049d28c);
    object_ptr = FUN_003b94a4();
    aux_ptr = FUN_00397f48();
    GT_STORE_P(object_ptr->ptr_8 , aux_ptr);
    GT_STORE_P(object_ptr->ptr_4 , gen_str_0049d298);
    object_ptr = FUN_003b942c();
    aux_ptr = FUN_003b94a4();
    GT_STORE_P(object_ptr->ptr_8 , aux_ptr);
    GT_STORE_P(object_ptr->ptr_4 , gen_str_0049d2a4);
  }
  return;
}
