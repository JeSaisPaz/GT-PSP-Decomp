/* GT PSP EBOOT 0x001c319c - leaf helper */
#include "p2r8_b07_00.h"
u8 *p2r8_p2r8_b07_00_001c319c(u8 *object, u32 value2, u32 value3)
{
  Frame_001c319c frame;
  LocalView_p2r8_b07_00_001c319c_tmp *aux_ptr;
  LocalView_p2r8_b07_00_001c319c_tmp *state;
  thunk_FUN_422e_001b6c3c(object, gen_arrs32_004f2ed8);
  state = (LocalView_p2r8_b07_00_001c319c_tmp *) FUN_001c3128(value2, value3);
  if (state != 0)
  {
    aux_ptr = GT_LOAD_P(LocalView_p2r8_b07_00_001c319c_tmp, state->ptr_4);
    if (aux_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a2444);
    }
    FUN_001b73e8(frame.slot_20, aux_ptr);
    if (((void *) object) != frame.slot_20)
    {
      FUN_8cdc_00257ad8(object, frame.slot_20[0]);
    }
    FUN_002579ec(frame.slot_20);
  }
  return object;
}
