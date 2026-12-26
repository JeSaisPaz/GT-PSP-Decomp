/* GT PSP EBOOT 0x003e03e4 - leaf helper */
#include "gen_bulk2_3d_d.h"

void gen_3d_d_003e03e4(GenObj_3d_d_arg0_1b40d0 *object, u32 value2, u32 value3)
{
  GenObj_3d_d_003e03e4_ptr *entry;
  object->f_0 = value2;
  entry = gen_callee_0035e344(0x14);
  entry->f_4 = 1;
  GT_STORE_P(entry->f_0 , gen_tbl_004c2958);
  entry->f_10 = value3;
  entry->f_8 = 1;
  entry->f_c = value2;
  GT_STORE_P(object->f_4 , entry);
  gen_callee_0038a380(&object->f_4, value2, value2);
  return;
}
