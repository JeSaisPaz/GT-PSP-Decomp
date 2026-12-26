/* GT PSP EBOOT 0x003119bc - leaf helper */
#include "gen_bulk2_2c_k.h"

u32 gen_2c_k_003119bc(GenObj_2c_k_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d5088);
  gen_callee_00311944(((void *) object) + 0xf8);
  return gen_callee_00309ddc(object);
}
