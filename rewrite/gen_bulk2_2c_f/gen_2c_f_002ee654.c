/* GT PSP EBOOT 0x002ee654 - leaf helper */
#include "gen_bulk2_2c_f.h"

void gen_2c_f_002ee654(GenObj_2c_f_arg0_a12f66 *value, u32 value2)
{
  GenFrame_002ee654 frame;
  u32 *handle;
  s32 offset;
  handle = (void *) GT_LOAD_P(void, value->f_8_ptr);
  if (handle == GT_LOAD_P(void, value->f_c))
  {
    frame.f_20[0] = value2;
    gen_callee_0043b648(((void *) value) + 4, handle, frame.f_20);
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
      offset = value->f_8;
    }
    value->f_8 = offset + 4;
  }
  return;
}
