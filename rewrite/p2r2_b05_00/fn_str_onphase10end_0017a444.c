/* GT PSP EBOOT 0x0017a444 - leaf helper */
#include "p2r2_b05_00.h"
void fn_str_onphase10end_0017a444(Arg0Object_533db7 *value, s32 value2)
{
  Frame_0017a444 frame;
  if (value2 != 0)
  {
    FUN_0017a404(value);
  }
  FUN_001670e4(value, value2);
  if ((value2 != 0) && ((value->u32_60 & 4) != 0))
  {
    FUN_00265b3c(frame.slot_1c, gen_str_0049f398);
    FUN_00277fd0(value, ((void *) value) + 0x1f4, frame.slot_1c);
    FUN_00265d68(frame.slot_1c);
    FUN_00265b3c(frame.slot_20, gen_str_0049f3a8);
    FUN_00277fd0(value, ((void *) value) + 0x1f8, frame.slot_20);
    FUN_00265d68(frame.slot_20);
  }
  return;
}
