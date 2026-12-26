/* GT PSP EBOOT 0x002cc75c - leaf helper */
#include "r5u_core.h"

void *r5u_core_002cc75c(R5uObj_002cc75c_value *value)
{
  R5uObj_002cc75c_ptr *entry;
  r5u_callee_003163f4(((void *) value) + 0x368);
  entry = (void *) GT_LOAD_P(void, value->f_364_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(R5uVfn_002cc75c_1, GT_LOAD_P(R5uVt_002cc75c_ptr, entry->f_0)->f_0)(entry, value->f_360);
    value->f_364 = 0;
    value->f_360 = 0;
  }
  return r5u_callee_00308808(((void *) value) + 0x248);
}
