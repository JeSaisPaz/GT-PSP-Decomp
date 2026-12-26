/* GT PSP EBOOT 0x00296c60 - leaf helper */
#include "p3_alclean_04.h"
void p3al_p3_alclean_04_00296c60(u32 value, u32 value2, s32 value3, void *value4)
{
  Frame_00296c60 frame;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    FUN_1eba_00294674(frame.slot_20, gt_ptr_from_u32(value2));
    if (frame.slot_20[0] == 0)
    {
      FUN_00257b7c(gen_str_004ae3cc);
    }
    FUN_00296ba0(frame.slot_20[0], value4);
    FUN_4202_002579ec(frame.slot_20);
  }
  return;
}
