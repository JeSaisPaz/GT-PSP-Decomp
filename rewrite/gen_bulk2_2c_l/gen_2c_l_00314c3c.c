/* GT PSP EBOOT 0x00314c3c - leaf helper */
#include "gen_bulk2_2c_l.h"

u32 gen_2c_l_00314c3c(GenObj_2c_l_arg0_7c7f8b *object, u32 value2)
{
  GenObj_2c_l_00314c3c_ptr *entry;
  entry = GT_LOAD_P(GenObj_2c_l_00314c3c_ptr, object->f_0);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_00314c3c_1, GT_LOAD_P(GenVt_00314c3c_ptr, entry->f_0)->f_10)(entry, value2, object->f_4);
  }
  return (u8) (entry != 0);
}
