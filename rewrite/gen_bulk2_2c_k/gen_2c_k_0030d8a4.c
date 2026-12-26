/* GT PSP EBOOT 0x0030d8a4 - initialize the object's embedded containers and clear its state fields */
#include "gen_bulk2_2c_k.h"

void gen_2c_k_0030d8a4(GenObj_2c_k_arg0_900b28 *object)
{
  u8 *base = (u8 *)object;
  GT_STORE_P(object->f_0 , gen_tbl_004d3ca8);
  gen_callee_0044888c(base + 4, object);
  object->f_10 = 0;
  gen_callee_00324d34(base + 0x14);
  gen_callee_0044882c(base + 0x40);
  gen_callee_0044882c(base + 0x4c);
  gen_callee_0044882c(base + 0x58);
  gen_callee_00324d34(base + 0x64);
  object->f_9c = 0;
  object->f_90 = 0;
  object->f_94 = 0;
  object->f_98 = 0;
  return;
}
