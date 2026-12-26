/* GT PSP EBOOT 0x00240614 - leaf helper */
#include "r4u_adhoc.h"

void *r4u_adhoc_00240614(R4uObj_00240614_value *value, s32 value2, void *value3, s32 value4)
{
  void *handle;
  if (value->f_18 < ((u32) (value2 + value4)))
  {
    handle = r4u_callee_003275e0(value2 + value4);
    r4u_callee_00375a88(handle, GT_LOAD_P(void, value->f_14), value->f_18);
    r4u_callee_00240598(value, handle, value4, 1);
  }
  return r4u_callee_00375a88(GT_LOAD_P(void, value->f_14) + value2, value3, value4);
}
