/* GT PSP EBOOT 0x0034e238 - leaf helper */
#include "gen_bulk2_33_c.h"

void gen_33_c_0034e238(GenObj_33_c_arg0_9a05ed *object, u32 value2, u32 value3, u32 value4)
{
  object->f_14 = value4;
  GT_STORE_P(object->f_0 , gen_tbl_004d6c68);
  GT_STORE_P(object->f_4 , gen_tbl_004d6c78);
  object->f_1c = value3;
  object->f_20 = value2;
  object->f_18 = value2;
  object->f_24 = 0;
  return;
}
