/* GT PSP EBOOT 0x001f5d1c - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f5d1c(void)
{
  Frame_001f5d1c frame;
  FUN_00409c90(GT_LOAD_P(void, gen_ptr_004f1b20), GT_LOAD_P(void, gen_ptr_004f1b24), frame.slot_20);
  if (GT_LOAD_P(void, gen_ptr_004f1b20) != 0)
  {
    thunk_FUN_00331254(GT_LOAD_P(void, gen_ptr_004f1b20), ((((u8 *) GT_LOAD_P(void, gen_ptr_004f1b28)) - ((u8 *) GT_LOAD_P(void, gen_ptr_004f1b20))) >> 2) << 2, 4);
  }
  return;
}
