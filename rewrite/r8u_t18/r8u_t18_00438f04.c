/* GT PSP EBOOT 0x00438f04 - leaf helper */
#include "r8u_t18.h"

void r8u_t18_00438f04(GenObj_t18_arg0_194eec *object, u32 value2)
{
  gen_callee_0031a2d4(object, value2);
  GT_STORE_P(object->f_0 , gen_tbl_004d2918);
  object->f_14 = 0;
  gen_callee_0031a1c0(object);
  return;
}
