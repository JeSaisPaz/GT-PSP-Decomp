/* GT PSP EBOOT 0x002c813c - leaf helper */
#include "r5u_core.h"

void r5u_core_002c813c(R5uObj_002c813c_object *object)
{
  R5uObj_002c813c_ptr *entry;
  r5u_callee_002c80ec(object);
  entry = (void *) GT_LOAD_P(void, object->f_4_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(R5uVfn_002c813c_1, GT_LOAD_P(R5uVt_002c813c_ptr, entry->f_0)->f_0)(entry, object->f_0);
    object->f_0 = 0;
    object->f_4 = 0;
  }
  return;
}
