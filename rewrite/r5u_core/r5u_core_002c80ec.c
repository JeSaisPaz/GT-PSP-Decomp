/* GT PSP EBOOT 0x002c80ec - leaf helper */
#include "r5u_core.h"

void r5u_core_002c80ec(R5uObj_002c80ec_object *object)
{
  s32 word;
  R5uObj_002c80ec_ptr *entry;
  s32 *handle;
  entry = GT_LOAD_P(R5uObj_002c80ec_ptr, object->f_0);
  handle = ((void *) entry) + 0xa8;
  r5u_callee_00330888(handle);
  if (((s8) entry->f_a4) == '\0')
  {
    (void) word;
  }
  else
  {
    do
    {
      r5u_callee_00330b2c(handle);
    }
    while (((s8) entry->f_a4) != '\0');
    (void) word;
  }
  GT_LOAD_FN(R5uVfn_002c80ec_1, GT_LOAD_P(R5uVt_002c80ec_ptr, entry->f_0)->f_20)(entry);
  r5u_callee_00330b24(handle);
  return;
}
