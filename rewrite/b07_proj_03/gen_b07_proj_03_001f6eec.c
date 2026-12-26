/* GT PSP EBOOT 0x001f6eec - leaf helper */
#include "b07_proj_03.h"
u32 gen_b07_proj_03_001f6eec(u32 value, void *value2)
{
  s32 state;
  s32 status;
  void *aux_ptr;
  void *temp_ptr;
  u32 result;
  state = FUN_001f6ec0(value);
  if ((state < 0) && ((status = FUN_dcc1_001f6ec0(value2), status < 0)))
  {
    aux_ptr = FUN_001f5b24(value);
    temp_ptr = FUN_91c7_001f5b24(value2);
    result = FUN_002071a4(aux_ptr, temp_ptr);
  }
  else
  {
    status = FUN_dcc1_001f6ec0(value2);
    result = (u32) (state == status);
  }
  return result;
}
