/* GT PSP EBOOT 0x0029eb40 - leaf helper */
#include "r5u_core.h"

s32 r5u_core_0029eb40(R5uObj_0029eb40_object *object)
{
  s8 result;
  R5uObj_0029eb40_ptr *entry;
  entry = GT_LOAD_P(R5uObj_0029eb40_ptr, object->f_0);
  if (entry == 0)
  {
    r5u_callee_00257b7c(r5u_str_004aeb50);
  }
  result = GT_LOAD_FN(R5uVfn_0029eb40_1, GT_LOAD_P(R5uVt_0029eb40_ptr, entry->f_0)->f_3c)(entry);
  return (s32) result;
}
