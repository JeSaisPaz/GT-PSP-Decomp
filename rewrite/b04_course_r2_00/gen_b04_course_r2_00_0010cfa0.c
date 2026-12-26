/* GT PSP EBOOT 0x0010cfa0 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_0010cfa0(Arg0Object_aa0c08 *object)
{
  void *aux_ptr;
  s32 state;
  aux_ptr = FUN_0035e344(0x18);
  FUN_0010cee0(aux_ptr);
  GT_STORE_P(object->ptr_0 , aux_ptr);
  if ((gen_u8_005729f8 == '\0') && ((state = FUN_0036041c(gen_arrs8_005729f8), state != 0)))
  {
    GT_STORE_P(gen_ptr_00572a00 , (GT_PTR32(void) *) gen_tbl_004c17c8);
    FUN_00360494(gen_arru8_005729f8);
  }
  GT_STORE_P(object->ptr_4 , gen_arru8_00572a00);
  return;
}
