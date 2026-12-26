/* GT PSP EBOOT 0x001758c0 - leaf helper */
#include "p2r5_b05_00.h"
void p2r5_p2r5_b05_00_001758c0(void *value, s32 value2)
{
  Frame_001758c0 frame;
  u8 *aux_ptr;
  aux_ptr = ((value2 * 4) + value) + 0x19c;
  thunk_FUN_00257ab8(frame.slot_20, gen_arrs32_004f2ed8);
  if (((void *) aux_ptr) != frame.slot_20)
  {
    FUN_8cdc_00257ad8(aux_ptr, frame.slot_20[0]);
  }
  FUN_002579ec(frame.slot_20);
  return;
}
