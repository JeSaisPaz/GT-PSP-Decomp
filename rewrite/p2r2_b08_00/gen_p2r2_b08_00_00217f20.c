/* GT PSP EBOOT 0x00217f20 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_00217f20(Arg0Object_4a6a3e *object)
{
  u32 result;
  s32 state;
  FUN_00272acc(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004ccc48);
  result = FUN_6e44_0035e344(0xc);
  FUN_0021734c(result);
  object->u32_14 = result;
  if ((gen_u8_00573108 == '\0') && ((state = FUN_8ad3_0036041c(gen_arrs8_00573108), state != 0)))
  {
    GT_STORE_P(gen_ptr_00573110 , (GT_PTR32(void) *) gen_tbl_004ccd58);
    FUN_00360494(gen_arru8_00573108);
  }
  GT_STORE_P(object->ptr_18 , gen_arru8_00573110);
  return;
}
