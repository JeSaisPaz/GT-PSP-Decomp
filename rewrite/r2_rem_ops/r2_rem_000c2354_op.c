/* GT PSP EBOOT 0x000c2354 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000c2354_op(GenObj_rem_arg0_73cb89 *object)
{
  GenObj_rem_000c2354_ptr *entry;
  entry = GT_LOAD_P(GenObj_rem_000c2354_ptr, object->f_4);
  GT_STORE_P(object->f_0 , gen_tbl_004bf348);
  if (entry != 0)
  {
    GT_STORE_P(entry->f_0 , gen_tbl_004bf3a8);
    gen_callee_00360654(entry);
  }
  GT_STORE_P(object->f_0 , gen_tbl_004bf3c0);
  return;
}
