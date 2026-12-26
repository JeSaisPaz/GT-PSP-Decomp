/* GT PSP EBOOT 0x002f75b4 - leaf helper */
#include "gen_bulk2_2c_g.h"

u32 gen_2c_g_002f75b4(GenObj_2c_g_arg0_58b23e *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7)
{
  gen_callee_002f74e8(object);
  GT_STORE_P(object->f_0 , gen_tbl_004d38a0);
  object->f_d4 = 0;
  return (u8) (gen_callee_002f6f44(object, value2, value3, value4, value5, value6, value7));
}
