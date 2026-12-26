/* GT PSP EBOOT 0x000c2454 - leaf helper */
#include "r2_rem_ops.h"

void *r2_rem_000c2454_op(GenObj_rem_arg0_bd2988 *object)
{
  GenObj_rem_000c2454_ptr *entry;
  GT_STORE_P(object->f_0 , gen_tbl_004bf348);
  entry = gen_callee_0035e344(0x18);
  GT_STORE_P(entry->f_0 , gen_tbl_004bf420);
  entry->f_4 = 0;
  entry->f_8 = 0;
  entry->f_c = 0;
  entry->f_10 = 0;
  entry->f_14 = 0;
  GT_STORE_P(object->f_4 , entry);
  return entry;
}
