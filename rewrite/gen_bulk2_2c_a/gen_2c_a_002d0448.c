/* GT PSP EBOOT 0x002d0448 - leaf helper */
#include "gen_bulk2_2c_a.h"

u32 gen_2c_a_002d0448(GenObj_2c_a_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d2e20);
  gen_data_0053c4dc = 0;
  return gen_callee_002cbfc4(object);
}
