/* GT PSP EBOOT 0x002f739c - leaf helper */
#include "gen_bulk2_2c_g.h"

u32 gen_2c_g_002f739c(GenVtObj_2c_g_004d36f8 *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6)
{
  gen_callee_002f7360(object);
  GT_STORE_P(object->f_0 , gen_tbl_004d37f0);
  gen_callee_0034eb48(((void *) object) + 0x2c);
  return (u8) (gen_callee_002f6d8c(object, value2, value3, value4, value5, value6));
}
