/* GT PSP EBOOT 0x0030d830 - leaf helper */
#include "gen_bulk2_2c_k.h"

void gen_2c_k_0030d830(GenObj_2c_k_arg0_900b28 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d3ca8);
  gen_callee_0044888c(((void *) object) + 4, object);
  object->f_10 = 0;
  gen_callee_00324d34(((void *) object) + 0x14);
  gen_callee_0044882c(((void *) object) + 0x40);
  gen_callee_0044882c(((void *) object) + 0x4c);
  gen_callee_0044882c(((void *) object) + 0x58);
  gen_callee_00324d34(((void *) object) + 0x64);
  object->f_9c = 0;
  object->f_90 = 0;
  object->f_94 = 0;
  object->f_98 = 0;
  return;
}
