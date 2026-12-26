/* GT PSP EBOOT 0x000f7e8c - leaf helper */
#include "p2_b03_00.h"
void fn_str_gtcourse_000f7e8c(s32 value, s32 value2)
{
  LocalView_p2_b03_00_000f7e8c_tmp *object_ptr;
  void *aux_ptr;
  if ((value == 1) && (value2 == 0xffff))
  {
    object_ptr = FUN_00397fc0();
    aux_ptr = FUN_00397f48();
    GT_STORE_P(object_ptr->ptr_8 , aux_ptr);
    GT_STORE_P(object_ptr->ptr_4 , gen_str_0049cd30);
    object_ptr = FUN_00397ed0();
    aux_ptr = FUN_00397fc0();
    GT_STORE_P(object_ptr->ptr_8 , aux_ptr);
    GT_STORE_P(object_ptr->ptr_4 , gen_str_0049cd3c);
    object_ptr = FUN_003b5194();
    aux_ptr = FUN_00397f48();
    GT_STORE_P(object_ptr->ptr_8 , aux_ptr);
    GT_STORE_P(object_ptr->ptr_4 , gen_str_0049cd58);
    object_ptr = FUN_003b94a4();
    aux_ptr = FUN_00397f48();
    GT_STORE_P(object_ptr->ptr_8 , aux_ptr);
    GT_STORE_P(object_ptr->ptr_4 , gen_str_0049cd64);
    object_ptr = FUN_003b942c();
    aux_ptr = FUN_003b94a4();
    GT_STORE_P(object_ptr->ptr_8 , aux_ptr);
    GT_STORE_P(object_ptr->ptr_4 , gen_str_0049cd70);
  }
  return;
}
