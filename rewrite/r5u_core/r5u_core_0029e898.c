/* GT PSP EBOOT 0x0029e898 - leaf helper */
#include "r5u_core.h"

float r5u_core_0029e898(R5uObj_0029e898_object *object)
{
  R5uObj_0029e898_ptr *entry;
  entry = GT_LOAD_P(R5uObj_0029e898_ptr, object->f_0);
  if (entry == 0)
  {
    r5u_callee_00257b7c(r5u_str_004aeb50);
  }
  /* tail call: the slot-0x54 getter returns a float in $f0 */
  return GT_LOAD_FN(R5uVfn_0029e898_1, GT_LOAD_P(R5uVt_0029e898_ptr, entry->f_0)->f_54)(entry);
}
