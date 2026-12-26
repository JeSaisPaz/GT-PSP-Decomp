/* GT PSP EBOOT 0x00118528 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_00118528(Arg0Object_2ac304 *object)
{
  void *aux_ptr;
  FUN_00122d60(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c1bf0);
  aux_ptr = FUN_0035e344(0xf0);
  FUN_0011835c(aux_ptr);
  GT_STORE_P(object->ptr_1f8 , aux_ptr);
  return;
}
