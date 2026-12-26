/* GT PSP EBOOT 0x002d1b4c - leaf helper */
#include "p2r5_b11_00.h"
void p2r5_p2r5_b11_00_002d1b4c(void *value, s32 value2)
{
  LocalView_p2r5_b11_00_002d1b4c_tmp *object_ptr;
  s32 state;
  object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) ((value + (value2 * 0x10)) + 4)));
  state = object_ptr->s32_4;
  object_ptr->u32_4 = 0xffffffff;
  if (state < 0)
  {
    return;
  }
  FUN_002db7f8(state, 1);
  return;
}
