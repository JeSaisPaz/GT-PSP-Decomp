/* GT PSP EBOOT 0x002fd62c - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002fd62c(GenObj_2c_retry_arg0_cf18be *value, u32 value2)
{
  GenFrame_002fd62c frame;
  u32 *handle;
  s32 offset;
  handle = (void *) GT_LOAD_P(void, value->f_3c_ptr);
  if (handle == GT_LOAD_P(void, value->f_40))
  {
    frame.f_20[0] = value2;
    gen_callee_7c334a_00443468(((void *) value) + 0x38, handle, frame.f_20);
  }
  else
  {
    if (handle == 0)
    {
      offset = 0;
    }
    else
    {
      *handle = value2;
      offset = value->f_3c;
    }
    value->f_3c = offset + 4;
  }
  return;
}
