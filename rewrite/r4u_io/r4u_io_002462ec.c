/* GT PSP EBOOT 0x002462ec - leaf helper */
#include "r4u_io.h"

void r4u_io_002462ec(u32 value, s32 value2, R4uObj_002462ec_object3 *object3)
{
  u32 result;
  R4uObj_002462ec_ptr *entry;
  (void) value;
  if (value2 < 1)
  {
    return;
  }
  entry = GT_LOAD_P(R4uObj_002462ec_ptr, object3->f_0);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004aad38);
  }
  result = GT_LOAD_FN(R4uVfn_002462ec_1, GT_LOAD_P(R4uVt_002462ec_ptr, entry->f_0)->f_3c)(entry);
  r4u_callee_00345858(r4u_arru32_00565524, result);
  return;
}
