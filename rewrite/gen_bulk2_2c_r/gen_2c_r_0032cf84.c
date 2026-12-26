/* GT PSP EBOOT 0x0032cf84 - leaf helper */
#include "gen_bulk2_2c_r.h"

void gen_2c_r_0032cf84(GenObj_2c_r_arg0_06da3d *value)
{
  GenFrame_0032cf84 frame;
  u64 result;
  if (((u8) value->f_5) != '\0')
  {
    value->f_6 = 0;
    result = gen_callee_0032a05c();
    frame.f_20[0] = gen_callee_0036b518((s32) result, (s32) (((u64) result) >> 0x20), 1000000, 0);
    *((u64 *) (((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) value))))))))))))) + 0x9638)) = frame.f_20[0];
    gen_callee_0032c8fc(value, frame.f_20, 8, 5, 1, 1);
  }
  return;
}
