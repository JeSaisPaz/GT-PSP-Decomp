/* GT PSP EBOOT 0x001cb584 - leaf helper */
#include "p2r3_b07_00.h"
s32 *gen_p2r3_b07_00_001cb584(s32 *object, u32 value2, u32 value3, s32 value4)
{
  Frame_001cb584 frame;
  LocalView_p2r3_b07_00_001cb584_tmp *aux_ptr;
  LocalView_p2r3_b07_00_001cb584_tmp *state;
  state = (LocalView_p2r3_b07_00_001cb584_tmp *) FUN_2dd3_001ca09c(value2, value3);
  thunk_FUN_15a5_00257ab8(object, gen_arrs32_004f2ed8);
  if (state != 0)
  {
    FUN_003304e0(gen_arru8_004f1134);
    state = (LocalView_p2r3_b07_00_001cb584_tmp *) FUN_2dd3_001ca1f4(value2, value3);
    if (object != ((void *) (&state->u32_c)))
    {
      FUN_56a5_00257ad8(object, state->u32_c);
    }
    FUN_0033057c(gen_arru8_004f1134);
    if ((value4 != 0) && ((*object) == 0))
    {
      FUN_001c949c(&frame.slot_30, value2);
      if (frame.slot_30 == 0)
      {
        FUN_00257b7c(gen_str_004a2984);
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
      FUN_001cb330(value2, value3, value4, object);
    }
  }
  return object;
}
