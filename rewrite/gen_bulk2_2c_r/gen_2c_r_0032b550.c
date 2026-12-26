/* GT PSP EBOOT 0x0032b550 - leaf helper */
#include "gen_bulk2_2c_r.h"

u32 gen_2c_r_0032b550(GenObj_2c_r_arg0_9eb78d *value, s32 value2)
{
  u32 word;
  word = 1;
  if (0 < value2)
  {
    word = 0;
    if (value2 < 6)
    {
      gen_callee_00332018(((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) value))))))))))))) + 0xb0, 0, 0x848);
      value->f_8f8 = value2;
      word = 1;
    }
  }
  return word;
}
