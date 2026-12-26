/* GT PSP EBOOT 0x00118480 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_00118480(Arg0Object_daf4a3 *object)
{
  void *aux_ptr;
  FUN_00122d60(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c1c48);
  aux_ptr = FUN_0035e344(0xf0);
  FUN_0011835c(aux_ptr);
  GT_STORE_P(object->ptr_1f8 , aux_ptr);
  object->u32_1fc = 0;
  FUN_001166bc(object);
  return;
}
