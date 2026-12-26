/* GT PSP EBOOT 0x00125f14 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00125f14(s32 value, s32 value2)
{
  Frame_00125f14 frame;
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      FUN_00125c64(gen_arru32_004ee910);
      FUN_00125d88(gen_arru32_004ee90c);
      FUN_001267d0(gen_arru32_004ee900);
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    FUN_003d9878(gen_data_004ee900, gen_data_004ee904, frame.slot_20);
    if (gen_data_004ee900 != 0)
    {
      FUN_00331254(gen_data_004ee900);
    }
    FUN_00125df0(gen_arru32_004ee90c);
    FUN_00125cb0(gen_arru32_004ee910);
  }
  return;
}
