/* GT PSP EBOOT 0x002bbb14 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002bbb14(R5uObj_002bbb14_object *object)
{
  s32 *handle;
  handle = ((void *) object) + 4;
  r5u_callee_00330888(handle);
  if (((s8) object->f_5c) != '\0')
  {
    object->f_5c_u8 = 0;
    GT_LOAD_FN(R5uVfn_002bbb14_1, GT_LOAD_P(R5uVt_002bbb14_object, object->f_0)->f_8)(object);
    r5u_callee_00330c1c(handle);
  }
  return r5u_callee_00330b24(handle);
}
