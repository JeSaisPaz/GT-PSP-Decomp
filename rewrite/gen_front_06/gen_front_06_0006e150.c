/* GT PSP EBOOT 0x0006e150 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006e150(GenObj_front_06_arg0_e1b17e *object, u32 value2, u32 value3)
{
  (void) value2;
  GenObj_front_06_0006e150_ptr *entry;
  GT_STORE_P(object->f_c , gen_tbl_004bba2c);
  GT_STORE_P(object->f_0 , gen_tbl_004bba00);
  entry = (void *) GT_LOAD_P(void, object->f_60_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_0006e150_1, GT_LOAD_P(GenVt_0006e150_ptr, entry->f_0)->f_0)(entry, object->f_5c, gt_ptr_from_u32(value3));
    object->f_60 = 0;
    object->f_5c = 0;
  }
  GT_STORE_P(object->f_c , gen_tbl_004d3310);
  gen_callee_3f8dcc_002f084c(&object->f_c_ptr1);
  GT_STORE_P(object->f_0 , gen_tbl_004bb428);
  gen_callee_b738e8_00360654(object);
  return;
}
