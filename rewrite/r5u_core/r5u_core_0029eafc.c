/* GT PSP EBOOT 0x0029eafc - leaf helper */
#include "r5u_core.h"

__attribute__((optimize("no-optimize-sibling-calls"))) u32 r5u_core_0029eafc(R5uObj_0029eafc_object *object)
{
  R5uObj_0029eafc_ptr *entry;
  entry = GT_LOAD_P(R5uObj_0029eafc_ptr, object->f_0);
  if (entry == 0)
  {
    r5u_callee_00257b7c(r5u_str_004aeb50);
  }
  return GT_LOAD_FN(R5uVfn_0029eafc_1, GT_LOAD_P(R5uVt_0029eafc_ptr, entry->f_0)->f_30)(entry);
}
