/* GT PSP EBOOT 0x0033e310 - initialize shared subobjects and destroy an instance */
#include "gen_bulk2_33_a_nt.h"

void gen_33_a_nt_0033e310(GenObj_33_a_nt_arg0_9eba0d *object)
{
  u8 *base = (u8 *)object;
  GT_STORE_P(object->f_0 , gen_tbl_004d69a0);
  gen_callee_0033c4c8(object);
  gen_callee_00324dc4(base + 0x12c);
  gen_callee_003283bc(base + 0xcc);
  gen_callee_00304420(object);
  gen_callee_00360654(object);
  return;
}
