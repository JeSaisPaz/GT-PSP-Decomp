/* GT PSP EBOOT 0x0032c8fc - leaf helper */
#include "gen_bulk2_2c_r.h"

u32 gen_2c_r_0032c8fc(GenObj_2c_r_arg0_066798 *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6)
{
  GenFrame_0032c8fc frame;
  s32 state;
  s32 state2;
  s32 offset;
  GenObj_2c_r_0032c8fc_ptr *entry;
  s32 offset2;
  frame.f_38 = value5 & 0xff;
  frame.f_34 = value6 & 0xff;
  if ((-1) < value->f_c)
  {
    entry = (void *) frame.f_9c8;
    frame.f_40 = value3;
    frame.f_3c = value4;
    state = gen_callee_0032bc48(value, entry, 0x10, 0, 0);
    if (0 < state)
    {
      if (value->f_5 != '\0')
      {
        offset = 0;
        offset2 = 0;
        while (1)
        {
          frame.f_9cc = entry->f_4;
          offset = offset + 1;
          frame.f_9d0 = frame.f_9c8[0];
          state2 = gen_callee2_00332170(&frame.f_9d0, ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) value))))))))))))) + 0xa0, 6);
          entry = ((void *) entry) + 0x98;
          if (state2 != 0)
          {
            state2 = gen_callee_0032c660(value, 0, frame.f_9d0, frame.f_9cc, gt_ptr_from_u32(value2), (s32) frame.f_40, frame.f_3c, (s8) frame.f_38, (s8) frame.f_34, 0);
            offset2 = offset2 + ((u32) (state2 == 0));
          }
          if (state == offset)
            break;
          frame.f_9c8[0] = entry->f_0;
        }

        if (offset2 < 1)
        {
          return 1;
        }
        return 0;
      }
      state = gen_callee_0032c660(value, 0, value->f_a8 | 1, value->f_ac, gt_ptr_from_u32(value2), (s32) frame.f_40, frame.f_3c, (s8) frame.f_38, (s8) frame.f_34, 0);
      if (state != 0)
      {
        return 1;
      }
    }
  }
  return 0;
}
