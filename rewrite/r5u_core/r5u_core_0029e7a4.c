/* GT PSP EBOOT 0x0029e7a4 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_0029e7a4(u32 value, R5uObj_0029e7a4_object2 *object2)
{
  R5uObj_0029e7a4_ptr *entry;
  entry = GT_LOAD_P(R5uObj_0029e7a4_ptr, object2->f_0);
  if (entry == 0)
  {
    r5u_callee_00257b7c(r5u_str_004aeb50);
  }
  GT_LOAD_FN(R5uVfn_0029e7a4_1, GT_LOAD_P(R5uVt_0029e7a4_ptr, entry->f_0)->f_c)(value, entry);
  return value;
}
