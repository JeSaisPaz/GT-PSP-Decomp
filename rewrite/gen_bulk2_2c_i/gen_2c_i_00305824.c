/* GT PSP EBOOT 0x00305824 - leaf helper */
#include "gen_bulk2_2c_i.h"

u32 gen_2c_i_00305824(GenObj_2c_i_arg0_2ff645 *object)
{
  GenObj_2c_i_00305824_ptr *entry;
  GenObj_2c_i_00305824_tmp *entry2;
  gen_callee_003304e0(gen_arru8_005433e8);
  gen_callee_00305394(GT_LOAD_P(GenObj_2c_i_00305824_tmp, object->f_0));
  gen_callee_0032d77c(((GenObj_2c_i_00305824_tmp *) ((void *) GT_LOAD_P(GenObj_2c_i_00305824_tmp, object->f_0) + 0x120)));
  entry2 = GT_LOAD_P(GenObj_2c_i_00305824_tmp, object->f_0);
  entry = GT_LOAD_P(GenObj_2c_i_00305824_ptr, entry2->f_110);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_00305824_1, GT_LOAD_P(GenVt_00305824_ptr, entry->f_0)->f_20)(entry);
    entry2 = GT_LOAD_P(GenObj_2c_i_00305824_tmp, object->f_0);
  }
  if (((u8) entry2->f_11c) != '\0')
  {
    gen_callee_003053d4(object);
  }
  return gen_callee_0033057c(gen_arru8_005433e8);
}
