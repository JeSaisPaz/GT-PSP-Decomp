/* GT PSP EBOOT 0x003d733c - leaf helper */
#include "gen_bulk2_3d_a.h"

void gen_3d_a_003d733c(GenObj_3d_a_arg0_39ca81 *object, u32 value2)
{
  GenObj_3d_a_003d733c_ptr *entry;
  object->f_0 = value2;
  entry = gen_callee_0035e344(0x10);
  entry->f_4 = 1;
  GT_STORE_P(entry->f_0 , gen_tbl_004c1798);
  entry->f_8 = 1;
  entry->f_c = value2;
  GT_STORE_P(object->f_4 , entry);
  gen_callee_0038a380(&object->f_4, value2, value2);
  return;
}
