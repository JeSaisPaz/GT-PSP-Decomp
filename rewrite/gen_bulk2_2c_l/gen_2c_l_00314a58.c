/* GT PSP EBOOT 0x00314a58 - leaf helper */
#include "gen_bulk2_2c_l.h"

void gen_2c_l_00314a58(GenObj_2c_l_arg1_b7a698 *object, GenObj_2c_l_arg1_b7a698 *object2)
{
  s8 state;
  u32 result;
  GenObj_2c_l_00314a58_ptr *entry;
  entry = GT_LOAD_P(GenObj_2c_l_00314a58_ptr, object2->f_0);
  state = object2->f_8;
  result = object2->f_4;
  object->f_8 = state;
  GT_STORE_P(object->f_0 , entry);
  object->f_4 = result;
  if (state == '\0')
  {
    return;
  }
  GT_LOAD_FN(GenVfn_00314a58_1, GT_LOAD_P(GenVt_00314a58_ptr, entry->f_0)->f_18)(entry, result);
  return;
}
