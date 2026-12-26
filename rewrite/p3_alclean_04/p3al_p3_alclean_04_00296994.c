/* GT PSP EBOOT 0x00296994 - leaf helper */
#include "p3_alclean_04.h"
void p3al_p3_alclean_04_00296994(u8 *object, u32 value2, s32 value3, u32 value4)
{
  Frame_00296994 frame;
  (void) value2;
  if (value3 == 1)
  {
    FUN_1eba_00294674(frame.slot_2c, gt_ptr_from_u32(value2));
    if (frame.slot_2c[0] == 0)
    {
      FUN_00257b7c(gen_str_004ae3cc);
    }
    FUN_00296948(&frame.slot_30, frame.slot_2c[0], value4);
    if (((void *) object) != (&frame.slot_30))
    {
      FUN_70d5_00257ad8(object, frame.slot_30);
    }
    FUN_002579ec(&frame.slot_30);
    FUN_4202_002579ec(frame.slot_2c);
  }
  return;
}
