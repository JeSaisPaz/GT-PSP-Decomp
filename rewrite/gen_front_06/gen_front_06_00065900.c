/* GT PSP EBOOT 0x00065900 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00065900(GenObj_front_06_arg0_ce2c3b *value)
{
  gen_callee_ec29ef_00324dcc(gt_u32_from_ptr(value));
  gen_callee_7e5df8_000ac7b8(((void *) value) + 0x28);
  gen_callee_7f3518_00076f08(((void *) value) + 0x74);
  gen_callee_2f0fab_00300d98(((void *) value) + 0x80, 0, 0, 0);
  gen_callee_707759_00107d30(((void *) value) + 0x90);
  GT_STORE_P(value->f_1a0 , gen_tbl_004d30f8);
  value->f_1a4 = 0;
  value->f_1a8 = 0;
  value->f_1ac = 0;
  gen_callee_8352e6_0038aa8c(&value->f_1a4, 8);
  gen_callee_8659ba_00066658(((void *) value) + 0x1b0);
  value->f_1c4 = 1;
  return;
}
