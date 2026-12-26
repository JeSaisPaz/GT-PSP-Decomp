/* GT PSP EBOOT 0x002f7b50 - leaf helper */
#include "gen_bulk2_2c_g.h"

u32 gen_2c_g_002f7b50(GenVtObj_2c_g_004d38f8 *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7)
{
  GenFrame_002f7b50 frame;
  gen_callee_002f74e8(object);
  GT_STORE_P(object->f_0 , gen_tbl_004d38f8);
  GT_STORE_P(object->f_d4 , gen_tbl_004d3954);
  object->f_d8 = 0;
  object->f_dc = 0;
  gen_callee_002f74b4(frame.f_100);
  gen_callee_002f70f8(frame.f_100, 0.0f);
  return (u8) (gen_callee_002f688c(object, value2, value3, value4, value5, value6, value7));
}
