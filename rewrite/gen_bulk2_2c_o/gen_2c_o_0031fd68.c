/* GT PSP EBOOT 0x0031fd68 - leaf helper */
#include "gen_bulk2_2c_o.h"

u32 gen_2c_o_0031fd68(GenObj_2c_o_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d55e0);
  gen_callee_0031ba64(gen_arru8_00564c8c, ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) object))))))))))))) + 0x2c);
  return gen_callee_00324dc4(((void *) object) + 4);
}
