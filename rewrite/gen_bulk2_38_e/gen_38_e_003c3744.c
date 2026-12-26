/* GT PSP EBOOT 0x003c3744 - leaf helper */
#include "gen_bulk2_38_e.h"

GenObj_38_e_arg0_549e99 *gen_38_e_003c3744(GenObj_38_e_arg0_549e99 *object, u32 value2, u32 *object3)
{
  GenObj_38_e_003c3744_ptr *entry;
  GenObj_38_e_003c3744_ptr2 *entry2;
  entry = gen_callee_0035e344(0xc);
  entry->f_4 = value2;
  GT_STORE_P(entry->f_0 , gen_tbl_004c1270);
  entry->f_8 = *object3;
  GT_STORE_P(object->f_0 , entry);
  entry2 = gen_callee_0035e344(0x10);
  entry2->f_4 = 1;
  GT_STORE_P(entry2->f_c , entry);
  GT_STORE_P(entry2->f_0 , gen_tbl_004c12a0);
  entry2->f_8 = 1;
  GT_STORE_P(object->f_4 , entry2);
  gen_callee_0038a380(&object->f_4, entry, entry);
  return object;
}
