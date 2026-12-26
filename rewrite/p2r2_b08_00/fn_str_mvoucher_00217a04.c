/* GT PSP EBOOT 0x00217a04 - leaf helper */
#include "p2r2_b08_00.h"
u32 fn_str_mvoucher_00217a04(u8 *object, void *object2)
{
  Frame_00217a04 frame;
  u32 result;
  u32 call_result;
  FUN_00217570(frame.slot_1c, object2);
  if (frame.slot_1c[0] == 0)
  {
    FUN_00257b7c(gen_str_004a6104);
  }
  result = FUN_002173cc(frame.slot_1c[0]);
  FUN_4202_002579ec(frame.slot_1c);
  call_result = FUN_002173b0(result);
  FUN_00281b1c(&frame.slot_20, call_result);
  if (((void *) object) != (&frame.slot_20))
  {
    FUN_00257ad8(object, frame.slot_20);
  }
  return FUN_002579ec(&frame.slot_20);
}
