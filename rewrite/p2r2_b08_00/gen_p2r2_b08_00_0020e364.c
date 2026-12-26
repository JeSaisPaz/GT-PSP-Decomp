/* GT PSP EBOOT 0x0020e364 - leaf helper */
#include "p2r2_b08_00.h"
u32 gen_p2r2_b08_00_0020e364(u8 *object, u32 value2)
{
  Frame_0020e364 frame;
  FUN_0020e150(frame.slot_1c, value2);
  if (GT_LOAD_P(LocalView_p2r2_b08_00_NestedView_0020e364_1, frame.slot_1c[0]) == 0)
  {
    FUN_00257b7c(gen_str_004a5930);
  }
  FUN_00281b1c(&frame.slot_20, ((u8) GT_LOAD_P(LocalView_p2r2_b08_00_NestedView_0020e364_1, frame.slot_1c[0])->s8_1d) != '\0');
  if (((void *) object) != (&frame.slot_20))
  {
    FUN_00257ad8(object, frame.slot_20);
  }
  FUN_002579ec(&frame.slot_20);
  return FUN_002579ec(frame.slot_1c);
}
