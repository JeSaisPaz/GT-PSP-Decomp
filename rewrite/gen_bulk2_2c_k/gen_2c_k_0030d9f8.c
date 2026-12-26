/* GT PSP EBOOT 0x0030d9f8 - leaf helper */
#include "gen_bulk2_2c_k.h"

void gen_2c_k_0030d9f8(GenObj_2c_k_arg0_0c64e2 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d3ca8);
  gen_callee_0030cf7c(object);
  gen_callee_00324be0(((void *) object) + 0x64);
  GT_STORE_P(object->f_58 , gen_tbl_004d3c98);
  gen_callee2_0031bd74(&object->f_58);
  GT_STORE_P(object->f_4c , gen_tbl_004d3c98);
  gen_callee2_0031bd74(&object->f_4c);
  GT_STORE_P(object->f_40 , gen_tbl_004d3c98);
  gen_callee2_0031bd74(&object->f_40);
  gen_callee_00324be0(((void *) object) + 0x14);
  gen_callee_00360654(object);
  return;
}
