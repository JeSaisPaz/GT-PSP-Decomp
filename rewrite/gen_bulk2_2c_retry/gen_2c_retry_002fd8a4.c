/* GT PSP EBOOT 0x002fd8a4 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002fd8a4(GenObj_2c_retry_arg0_3822b0 *object, s32 value2)
{
  GenFrame_002fd8a4 frame;
  u16 *handle;
  s32 offset;
  GenObj_2c_retry_002fd8a4_tmp2 *entry;
  entry = ((void *) GT_LOAD_P(GenObj_2c_retry_002fd8a4_tmp2, object->f_0)) + (value2 * 0xf0);
  frame.f_20[0] = (u16) value2;
  if ((entry->f_e2 & 0x80) != 0)
  {
    handle = (void *) GT_LOAD_P(void, object->f_30_ptr);
    if (handle == GT_LOAD_P(void, object->f_34))
    {
      gen_callee_42b860_00443ea4(((void *) object) + 0x2c, handle, frame.f_20);
    }
    else
    {
      if (handle == 0)
      {
        offset = 0;
      }
      else
      {
        *handle = frame.f_20[0];
        offset = object->f_30;
      }
      object->f_30 = offset + 2;
    }
    entry->f_e2 = entry->f_e2 & 0xdf7b;
  }
  return;
}
