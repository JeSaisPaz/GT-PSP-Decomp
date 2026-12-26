/* GT PSP EBOOT 0x001240f4 - leaf helper */
#include "b04_course_03.h"
float gen_b04_course_03_001240f4(void *object1)
{
  LocalView_b04_course_03_001240f4_tmp *object_ptr;
  object_ptr = FUN_e85b_001237b4(object1);
  return GenDivF((float) object_ptr->s32_90, gen_fdata_00486884);
}
