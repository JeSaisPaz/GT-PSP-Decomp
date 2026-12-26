/* GT PSP EBOOT 0x001801d0 - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001801d0(Arg0Object_402260 *value, u32 value2)
{
  Frame_001801d0 frame;
  s32 state;
  u32 *aux_ptr;
  GT_STORE_P(frame.slot_2c[0] , gen_arru8_00570fdc);
  FUN_00183a74(value2, frame.slot_2c);
  while (state = FUN_0ed3_00183a74(value2, frame.slot_2c), (state != (-1)) && (state != 0x7d))
  {
    state = GT_LOAD_FN(Vcall_001801d0_1, GT_LOAD_P(Vtable_001801d0_obj1, ((LocalView_p2_b06_00_001801d0_obj1 *) GT_LOAD_P(void, value->voidptr_c))->ptr_0)->ptr_8)(GT_LOAD_P(void, value->voidptr_c), value2, frame.slot_2c);
    if (state == 0)
    {
      FUN_0018282c(value2, 0);
    }
  }

  aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc));
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_2c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, frame.slot_30);
  }
  return;
}
