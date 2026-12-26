/* GT PSP EBOOT 0x0029e9a8 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_0029e9a8(R5uObj_0029e9a8_object *object)
{
  R5uObj_0029e9a8_ptr *entry;
  entry = GT_LOAD_P(R5uObj_0029e9a8_ptr, object->f_0);
  if (entry == 0)
  {
    r5u_callee_00257b7c(r5u_str_004aeb50);
  }
  return GT_LOAD_FN(R5uVfn_0029e9a8_1, GT_LOAD_P(R5uVt_0029e9a8_ptr, entry->f_0)->f_44)(entry);
}
