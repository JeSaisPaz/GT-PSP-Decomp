/* GT PSP EBOOT 0x0031fc8c - leaf helper */
#include "gen_bulk2_2c_o.h"

u32 gen_2c_o_0031fc8c(GenObj_2c_o_arg0_0acb51 *object, u32 value2, u32 value3, u32 value4)
{
  s64 offset;
  GT_STORE_P(object->f_0 , gen_tbl_004d55e0);
  gen_callee_00324dcc(((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) object))))))))))))) + 4);
  gen_callee_0044bbf4(((void *) object) + 0x2c, object);
  object->f_38 = value2;
  offset = gen_callee_0032a05c();
  object->f_40 = offset + ((((u64) value4) << 32) | ((u32) value3));
  return gen_callee_0031b9b4(gen_arru8_00564c8c, ((void *) object) + 0x2c);
}
