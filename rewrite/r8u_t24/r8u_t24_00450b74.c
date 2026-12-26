/* GT PSP EBOOT 0x00450b74 - leaf helper */
#include "r8u_t24.h"

void r8u_t24_00450b74(GenObj_t24_arg0_726c5d *object, u32 value2)
{
  gen_callee_00361660(object);
  GT_STORE_P(object->f_0 , gen_tbl_004d7088);
  object->f_70 = 0;
  object->f_74 = 0;
  object->f_75 = 0;
  object->f_78 = 0;
  object->f_7c = 0;
  object->f_80 = 0;
  object->f_84 = 0;
  gen_callee_00450a7c(object, value2);
  return;
}
