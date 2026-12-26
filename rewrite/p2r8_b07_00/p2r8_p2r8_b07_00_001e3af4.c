/* GT PSP EBOOT 0x001e3af4 - leaf helper */
#include "p2r8_b07_00.h"
s32 *p2r8_p2r8_b07_00_001e3af4(s32 *object, u32 value2, u32 value3, s32 value4)
{
  Frame_001e3af4 frame;
  LocalView_p2r8_b07_00_001e3af4_tmp *object_ptr;
  u32 state;
  s32 status;
  thunk_FUN_f217_00165188(object, gen_arrs32_004f2ed8);
  FUN_003304e0(gen_arru8_004f175c);
  status = FUN_001e2b00(value2);
  state = ((u32) (((s32) value3) < status)) & ((~value3) >> 0x1f);
  if ((state != 0) && ((object_ptr = FUN_001e1814(value2, value3), object != ((void *) (&object_ptr->u32_c)))))
  {
    FUN_56a5_00257ad8(object, object_ptr->u32_c);
  }
  FUN_0033057c(gen_arru8_004f175c);
  if (((state != 0) && (value4 != 0)) && ((*object) == 0))
  {
    FUN_001e1d98(&frame.slot_30, value2);
    if (frame.slot_30 == 0)
    {
      FUN_00257b7c(gen_str_004a3a08);
    }
    FUN_6c6e_fix9c1d11_00273444(frame.slot_2c, frame.slot_30);
    FUN_00165244(frame.slot_28, frame.slot_2c);
    if (object != frame.slot_28)
    {
      FUN_f599_00257ad8(object, frame.slot_28[0]);
    }
    FUN_4202_002579ec(frame.slot_28);
    FUN_002579ec(frame.slot_2c);
    FUN_4202_002579ec(&frame.slot_30);
    FUN_001e378c(value2, value3, value4, object);
  }
  return object;
}
