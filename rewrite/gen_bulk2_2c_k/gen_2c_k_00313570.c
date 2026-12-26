/* GT PSP EBOOT 0x00313570 - leaf helper */
#include "gen_bulk2_2c_k.h"

void gen_2c_k_00313570(GenObj_2c_k_arg0_77600a *object)
{
  GenFrame_00313570 frame;
  GT_STORE_P(frame.f_20 , gen_arru8_00555100);
  frame.f_1c = 0x8000;
  gen_callee_00314264(object, &frame.f_20);
  GT_STORE_P(object->f_0 , gen_tbl_004d51a0);
  gen_callee_00324d34(((void *) object) + 0x18d4);
  gen_callee_00324d34(((void *) object) + 0x1900);
  gen_callee_00324d34(((void *) object) + 0x192c);
  gen_callee_00324d34(((void *) object) + 0x1958);
  gen_callee_00324d34(((void *) object) + 0x1984);
  gen_callee_00324d34(((void *) object) + 0x19b0);
  object->f_19fc = 0;
  object->f_19dc = 0;
  object->f_19dd = 0;
  object->f_19e4 = 0;
  object->f_19e8 = 0;
  object->f_19ec = 0;
  object->f_19f0 = 0;
  return;
}
