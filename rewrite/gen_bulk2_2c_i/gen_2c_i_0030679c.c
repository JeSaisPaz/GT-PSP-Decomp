/* GT PSP EBOOT 0x0030679c - leaf helper */
#include "gen_bulk2_2c_i.h"

u32 gen_2c_i_0030679c(GenObj_2c_i_arg0_19fb67 *object, s32 value2)
{
  GenObj_2c_i_0030679c_tmp *entry;
  GenObj_2c_i_0030679c_ptr *entry2;
  gen_callee_003304e0(gen_arru8_005433e8);
  if (value2 == 0)
  {
    entry = GT_LOAD_P(GenObj_2c_i_0030679c_tmp, object->f_0);
    value2 = gen_data_004dca24;
  }
  else
  {
    entry = GT_LOAD_P(GenObj_2c_i_0030679c_tmp, object->f_0);
  }
  entry2 = GT_LOAD_P(GenObj_2c_i_0030679c_ptr, entry->f_110);
  if ((entry2 != 0) && ((value2 == 2) || ((value2 == 5) && ((entry = GT_LOAD_FN(GenVfn_0030679c_1, GT_LOAD_P(GenVt_0030679c_ptr, entry2->f_0)->f_18)(entry2), entry == ((void *) 5))))))
  {
    GT_LOAD_FN(GenVfn_0030679c_2, GT_LOAD_P(GenVt_0030679c_ptr, entry2->f_0)->f_14)(entry2);
  }
  return gen_callee_0033057c(gen_arru8_005433e8);
}
