/* GT PSP EBOOT 0x003d9878 - leaf helper */
#include "gen_bulk2_3d_c.h"

void gen_3d_c_003d9878(GenObj_3d_c_arg0_eb104c *value, void *value2)
{
  GenFrame_003d9878 frame;
  s32 *handle;
  while (value != value2)
  {
    gen_callee_003d97d8(value->f_4, value->f_8, frame.f_20);
    handle = (void *) (&value->f_4);
    value = ((void *) value) + 0x10;
    if ((*handle) != 0)
    {
      gen_callee_00331254(*handle);
    }
  }

  return;
}
