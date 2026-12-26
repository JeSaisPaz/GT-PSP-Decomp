/* GT PSP EBOOT 0x00409d50 - leaf helper */
#include "p2r8_b16_00.h"
void p2r8_p2r8_b16_00_00409d50(u32 value, Arg1Object_1940b0 *value2)
{
  Frame_00409d50 frame;
  s32 state;
  u32 *aux_ptr;
  void *temp_ptr;
  while (value2 != 0)
  {
    p2r8_p2r8_b16_00_00409d50(value, GT_LOAD_P(void, value2->voidptr_c));
    temp_ptr = GT_LOAD_P(void, value2->voidptr_8);
    aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, value2->voidptr_10)) + (-0xc));
    if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, value2->voidptr_10)) + (-4)), 0xffffffff), state < 1)))
    {
      FUN_0038142c(aux_ptr, frame.slot_30);
    }
    thunk_FUN_2d65_00257c54(value2, 0x18, 4);
    value2 = temp_ptr;
  }

  return;
}
