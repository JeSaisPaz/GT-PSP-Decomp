/* GT PSP EBOOT 0x0017599c - leaf helper */
#include "p2r2_b05_00.h"
void gen_p2r2_b05_00_0017599c(u8 *value)
{
  Frame_0017599c frame;
  u8 *aux_ptr;
  s32 offset;
  offset = 0;
  aux_ptr = value + 0x19c;
  do
  {
    thunk_FUN_00257ab8(frame.slot_30, gen_arrs32_004f2ed8);
    offset = offset + 1;
    if (((void *) aux_ptr) != frame.slot_30)
    {
      FUN_8cdc_00257ad8(aux_ptr, frame.slot_30[0]);
    }
    aux_ptr = aux_ptr + 4;
    FUN_002579ec(frame.slot_30);
  }
  while (offset != 4);
  return;
}
