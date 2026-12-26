/* GT PSP EBOOT 0x002bf784 - leaf helper */
#include "r5u_core.h"

void r5u_core_002bf784(R5uObj_002bf784_object *object)
{
  R5uObj_002bf784_ptr *entry;
  entry = (void *) GT_LOAD_P(void, object->f_4_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(R5uVfn_002bf784_1, GT_LOAD_P(R5uVt_002bf784_ptr, entry->f_0)->f_0)(entry, object->f_0);
    object->f_0 = 0;
    object->f_4 = 0;
  }
  return;
}
