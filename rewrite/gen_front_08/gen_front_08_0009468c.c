/* GT PSP EBOOT 0x0009468c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009468c(float value_float, GenObj_front_08_arg1_46e7d7 *value2, u32 value3)
{
  u32 result;
  u32 result2;
  GenObj_front_08_0009468c_ptr *entry;
  GenFp_0009468c_ptr2 word;
  u32 result3;
  if ((value2->f_40 == 0) || (value2->f_34 == 0))
  {
    return 0;
  }
  result = gen_callee_64112e_00149934(value2->f_34, value3);
  entry = (void *) GT_LOAD_P(void, value2->f_40_ptr);
  word = GT_LOAD_FN(GenFp_0009468c_ptr2, GT_LOAD_P(GenVt_0009468c_ptr, entry->f_0)->f_34);
  result2 = gen_callee_2c1e45_00148f58(value2->f_34_u32, value3);
  result3 = (*word)(value_float, entry, result, result2);
  return result3;
}
