/* GT PSP EBOOT 0x0011835c - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011835c(Arg0Object_e4036c *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004c1ca0);
  object->u32_4 = 0;
  FUN_001223ec(&object->voidptr_2c);
  GT_STORE_P(object->ptr_2c , gen_tbl_004c2178);
  FUN_001223ec(&object->voidptr_58);
  GT_STORE_P(object->ptr_58 , gen_tbl_004c2178);
  FUN_001223ec(&object->voidptr_84);
  GT_STORE_P(object->ptr_84 , gen_tbl_004c2178);
  FUN_00122488(&object->voidptr_2c, gen_arrs32_004d9bb8, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
  FUN_00122488(&object->voidptr_58, gen_arrs32_004d9bd0, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
  FUN_00122488(&object->voidptr_84, gen_arrs32_004d9bb8, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
  FUN_00116a34(object);
  return;
}
