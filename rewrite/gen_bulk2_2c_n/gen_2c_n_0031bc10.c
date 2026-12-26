/* GT PSP EBOOT 0x0031bc10 - leaf helper */
#include "gen_bulk2_2c_n.h"

void gen_2c_n_0031bc10(GenObj_2c_n_arg1_a3262f *value, GenObj_2c_n_arg1_a3262f *value2, GenObj_2c_n_arg2_e0daa6 *value3)
{
  GenObj_2c_n_0031bc10_tmp *entry;
  if (value2 == 0)
  {
    gen_callee2_0031bbec(value, value3);
    return;
  }
  entry = (void *) GT_LOAD_P(GenObj_2c_n_arg2_e0daa6, value2->f_4);
  GT_STORE_P(value3->f_8 , value2);
  GT_STORE_P(value3->f_4 , entry);
  if (entry == 0)
  {
    GT_STORE_P(value->f_4 , value3);
  }
  else
  {
    GT_STORE_P(entry->f_8 , value3);
  }
  GT_STORE_P(value2->f_4 , value3);
  return;
}
