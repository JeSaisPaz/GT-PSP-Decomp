/* GT PSP EBOOT 0x00102670 - leaf helper */
#include "b04_course_r2_00.h"
void fn_str_gtcourse_00102670(s32 value, s32 value2)
{
  LocalView_b04_course_r2_00_00102670_tmp *object_ptr;
  void *aux_ptr;
  if ((value == 1) && (value2 == 0xffff))
  {
    object_ptr = FUN_00397fc0();
    aux_ptr = FUN_00397f48();
    GT_STORE_P(object_ptr->ptr_8 , aux_ptr);
    GT_STORE_P(object_ptr->ptr_4 , gen_str_0049d66c);
    object_ptr = FUN_00397ed0();
    aux_ptr = FUN_00397fc0();
    GT_STORE_P(object_ptr->ptr_8 , aux_ptr);
    GT_STORE_P(object_ptr->ptr_4 , gen_str_0049d678);
    object_ptr = FUN_003b5194();
    aux_ptr = FUN_00397f48();
    GT_STORE_P(object_ptr->ptr_8 , aux_ptr);
    GT_STORE_P(object_ptr->ptr_4 , gen_str_0049d694);
    object_ptr = FUN_003b94a4();
    aux_ptr = FUN_00397f48();
    GT_STORE_P(object_ptr->ptr_8 , aux_ptr);
    GT_STORE_P(object_ptr->ptr_4 , gen_str_0049d6a0);
    object_ptr = FUN_003b942c();
    aux_ptr = FUN_003b94a4();
    GT_STORE_P(object_ptr->ptr_8 , aux_ptr);
    GT_STORE_P(object_ptr->ptr_4 , gen_str_0049d6ac);
  }
  return;
}
