/* GT PSP EBOOT 0x002c7c10 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002c7c10(R5uObj_002c7c10_object *object)
{
  s32 word;
  s32 *handle;
  handle = ((void *) object) + 0xa8;
  r5u_callee_00330888(handle);
  if (((s8) object->f_a4) == '\0')
  {
    (void) word;
  }
  else
  {
    do
    {
      r5u_callee_00330b2c(handle);
    }
    while (((s8) object->f_a4) != '\0');
    (void) word;
  }
  GT_LOAD_FN(R5uVfn_002c7c10_1, GT_LOAD_P(R5uVt_002c7c10_object, object->f_0)->f_20)(object);
  return r5u_callee_00330b24(handle);
}
