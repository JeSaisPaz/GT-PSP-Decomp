/* GT PSP EBOOT 0x002c89d0 - leaf helper */
#include "r5u_core.h"

void r5u_core_002c89d0(R5uObj_002c89d0_object *object)
{
  R5uObj_002c89d0_ptr *entry;
  r5u_callee_002c86b4(object);
  entry = (void *) GT_LOAD_P(void, object->f_4_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(R5uVfn_002c89d0_1, GT_LOAD_P(R5uVt_002c89d0_ptr, entry->f_0)->f_0)(entry, object->f_0);
    object->f_0 = 0;
    object->f_4 = 0;
  }
  return;
}
