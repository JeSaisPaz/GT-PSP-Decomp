/* GT PSP EBOOT 0x0042422c - leaf helper */
#include "gen_bulk2_3d_x.h"

u32 gen_3d_x_0042422c(GenObj_3d_x_arg0_da3104 *value)
{
  GenObj_3d_x_0042422c_tmp *entry;
  entry = GT_LOAD_P(GenObj_3d_x_0042422c_tmp, value->f_8);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad4e0);
  }
  return (u8) (GT_LOAD_P(void, entry->f_50) != 0);
}
