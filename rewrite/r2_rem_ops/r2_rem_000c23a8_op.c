/* GT PSP EBOOT 0x000c23a8 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000c23a8_op(GenObj_rem_arg0_bf75bf *object)
{
  GenObj_rem_000c23a8_ptr *entry;
  entry = GT_LOAD_P(GenObj_rem_000c23a8_ptr, object->f_4);
  GT_STORE_P(object->f_0 , gen_tbl_004bf348);
  if (entry != 0)
  {
    GT_STORE_P(entry->f_0 , gen_tbl_004bf3a8);
    gen_callee_00360654(entry);
  }
  GT_STORE_P(object->f_0 , gen_tbl_004bf3c0);
  return;
}
