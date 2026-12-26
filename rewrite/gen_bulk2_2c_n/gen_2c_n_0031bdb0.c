/* GT PSP EBOOT 0x0031bdb0 - leaf helper */
#include "gen_bulk2_2c_n.h"

s32 gen_2c_n_0031bdb0(GenObj_2c_n_arg0_8c9a84 *value)
{
  s32 offset;
  GenObj_2c_n_0031bdb0_tmp2 *entry;
  offset = 0;
  for (entry = GT_LOAD_P(GenObj_2c_n_0031bdb0_tmp2, value->f_4); entry != 0; entry = GT_LOAD_P(GenObj_2c_n_0031bdb0_tmp2, entry->f_8))
  {
    offset = offset + 1;
  }

  return offset;
}
