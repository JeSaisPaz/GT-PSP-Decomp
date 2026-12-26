/* GT PSP EBOOT 0x000ac418 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000ac418_op(GenObj_rem_arg0_96020e *object, GenObj_rem_arg1_c3bc51 *object2, GenObj_rem_arg1_c3bc51 *object3)
{
  GenObj_rem_000ac418_tmp *entry;
  gen_callee_002bc640(object);
  GT_STORE_P(object->f_30 , gen_func_000acc18);
  GT_STORE_P(object->f_0 , gen_tbl_004befc0);
  object->f_20 = 0;
  object->f_24 = 0;
  object->f_28 = 0;
  object->f_2c = 0;
  object->f_34 = 0;
  object->f_38 = object2->f_0;
  entry = GT_LOAD_P(GenObj_rem_000ac418_tmp, object2->f_4);
  GT_STORE_P(object->f_3c , entry);
  if (entry != 0)
  {
    GT_STORE_P(entry->f_4 , ((void *) GT_LOAD_P(void, entry->f_4)) + 1);
  }
  object->f_48 = object3->f_0;
  entry = GT_LOAD_P(GenObj_rem_000ac418_tmp, object3->f_4);
  GT_STORE_P(object->f_4c , entry);
  if (entry != 0)
  {
    GT_STORE_P(entry->f_4 , ((void *) GT_LOAD_P(void, entry->f_4)) + 1);
  }
  GT_STORE_P(object->f_58 , gen_arru8_005712a4);
  object->f_5c = 0;
  object->f_50 = 0;
  object->f_54 = 0;
  return;
}
