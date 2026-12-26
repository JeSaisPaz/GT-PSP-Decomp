/* GT PSP EBOOT 0x0010eea4 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_0010eea4(Arg0Object_416fd1 *object)
{
  u32 result;
  s32 state;
  result = FUN_6e44_0035e344(0x900);
  FUN_0010ec0c(result);
  object->u32_0 = result;
  if ((gen_u8_00572a08 == '\0') && ((state = FUN_0036041c(gen_arrs8_00572a08), state != 0)))
  {
    GT_STORE_P(gen_ptr_00572a10 , (GT_PTR32(void) *) gen_tbl_004c1810);
    FUN_00360494(gen_arru8_00572a08);
  }
  GT_STORE_P(object->ptr_4 , gen_arru8_00572a10);
  return;
}
