/* GT PSP EBOOT 0x0032d328 - leaf helper */
#include "gen_bulk2_2c_r.h"

void gen_2c_r_0032d328(GenObj_2c_r_arg0_9eb78d *value, u32 value2)
{
  GenFrame_0032d328 frame;
  GenObj_2c_r_0032d328_tmp *entry;
  s32 state;
  s32 offset;
  const u8 *address = gt_ptr_from_u32(value2);
  state = value->f_8f8;
  if (0 < state)
  {
    offset = 0;
    do
    {
      entry = gen_callee2_0032b948(value, offset);
      offset = offset + 1;
      if (entry->f_4 != 0)
      {
        frame.f_138 = entry->f_0;
        frame.f_134 = entry->f_4_u32;
        frame.f_130 = entry->f_a0;
        frame.f_12c = entry->f_a4;
        gen_callee_00375a88(frame.f_128, ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) entry))))))))))))) + 0xa8, entry->f_4_u32);
        gen_callee_0032c660(value, 0, address[0] | ((u32) address[1] << 8) | ((u32) address[2] << 16) | ((u32) address[3] << 24), address[4] | ((u32) address[5] << 8), &frame.f_138, (s32) (frame.f_134 + 0x10), 3, 1, 1, 0);
        state = value->f_8f8;
      }
    }
    while (offset < state);
  }
  return;
}
