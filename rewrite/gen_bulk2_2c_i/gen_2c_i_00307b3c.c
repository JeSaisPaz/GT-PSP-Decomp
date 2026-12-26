/* GT PSP EBOOT 0x00307b3c - leaf helper */
#include "gen_bulk2_2c_i.h"

u32 gen_2c_i_00307b3c(GenObj_2c_i_arg0_313008 *object, u32 value2, GenObj_2c_i_arg2_9266ff *value3)
{
  GenFrame_00307b3c frame;
  s32 state;
  GenObj_2c_i_00307b3c_ptr *entry;
  if (object->f_8 == '\0')
  {
    gen_callee_0030899c(value3, value2, 0, 0);
    state = value3->f_4;
  }
  else
  {
    frame.f_40 = object->f_10;
    frame.f_44 = object->f_c;
    frame.f_48 = 1;
    gen_callee_003089ac(value3, value2, &frame.f_48);
    state = value3->f_4;
  }
  if (state == 0)
  {
    GT_STORE_P(frame.f_50 , &frame.f_3c);
    frame.f_4c = 0x10;
    state = gen_callee_00308650(value3, &frame.f_50);
    if ((0xf < state) && (((((frame.f_3c << 0x18) | (((frame.f_3c >> 8) & 0xff) << 0x10)) | (((frame.f_3c >> 0x10) & 0xff) << 8)) | (frame.f_3c >> 0x18)) == 0x33627067))
    {
      frame.f_54 = 0x10;
      GT_STORE_P(frame.f_58 , &frame.f_2c);
      state = gen_callee_00308650(value3, &frame.f_58);
      if (0xf < state)
      {
        entry = gen_callee2_003274d8(0x10, (((frame.f_24 << 0x18) | (((frame.f_24 >> 8) & 0xff) << 0x10)) | (((frame.f_24 >> 0x10) & 0xff) << 8)) | (frame.f_24 >> 0x18));
        entry->f_4 = frame.f_38;
        GT_STORE_P(frame.f_60 , ((void *) entry) + 0x20);
        entry->f_8 = frame.f_34;
        entry->f_c = frame.f_30;
        entry->f_10 = frame.f_2c;
        entry->f_14 = frame.f_28;
        entry->f_18 = frame.f_24;
        entry->f_1c = frame.f_20;
        entry->f_0 = frame.f_3c;
        frame.f_5c = ((((frame.f_24 << 0x18) | (((frame.f_24 >> 8) & 0xff) << 0x10)) | (((frame.f_24 >> 0x10) & 0xff) << 8)) | (frame.f_24 >> 0x18)) - 0x20;
        gen_callee_00308650(value3, &frame.f_60);
        gen_callee2_003071f8(entry, entry);
        GT_STORE_P(object->f_4 , entry);
        object->f_0 = 0;
        return 1;
      }
    }
    gen_callee_00308778(value3);
  }
  return 0;
}
