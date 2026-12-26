/* GT PSP EBOOT 0x003407d4 - initialize shared subobjects and destroy an instance */
#include "gen_bulk2_33_a_nt.h"

void *gen_33_a_nt_003407d4(GenObj_33_a_nt_arg0_9eba0d *object)
{
  u8 *base = (u8 *)object;
  GT_STORE_P(object->f_0 , gen_tbl_004d69a0);
  gen_callee_0033c4c8(object);
  gen_callee_00324dc4(base + 0x12c);
  gen_callee_003283bc(base + 0xcc);
  return gen_callee_00304420(object);
}
