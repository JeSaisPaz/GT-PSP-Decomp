/* GT PSP EBOOT 0x003322b8 - leaf helper */
#include "gen_bulk2_2c_t.h"

u32 gen_2c_t_003322b8(GenObj_2c_t_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d6878);
  return gt_u32_from_ptr((void *) gen_tbl_004d6878);
}
