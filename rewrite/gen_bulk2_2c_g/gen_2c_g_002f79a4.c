/* GT PSP EBOOT 0x002f79a4 - leaf helper */
#include "gen_bulk2_2c_g.h"

u32 gen_2c_g_002f79a4(GenObj_2c_g_arg0_25cfce *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d3738);
  GT_STORE_P(object->f_28 , gen_tbl_004d377c);
  object->f_24 = 0x3f800000;
  object->f_4 = 0;
  object->f_8 = 0;
  object->f_c = 0;
  object->f_10 = 0;
  object->f_14 = 0;
  object->f_18 = 0;
  object->f_1c = 0;
  object->f_20 = 0;
  gen_callee_0034e84c(((void *) object) + 0x2c);
  return (u8) (gen_callee_002f6ccc(object, value2, value3, value4, value5, value6));
}
