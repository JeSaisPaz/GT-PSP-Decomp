/* GT PSP EBOOT 0x0027a7e8 - leaf helper */
#include "p2_b09_00.h"
void gen_p2_b09_00_0027a7e8(u32 value, s32 *object2, void *value3)
{
  Frame_0027a7e8 frame;
  if ((*object2) != gen_data_004f2fdc)
  {
    thunk_FUN_422e_00259424(frame.slot_30, value3);
    if (GT_LOAD_P(LocalView_p2_b09_00_0027a7e8_obj1, frame.slot_30[0]) == 0)
    {
      FUN_00257b7c(gen_str_004ad358);
    }
    GT_LOAD_FN(Vcall_0027a7e8_1, GT_LOAD_P(Vtable_0027a7e8_obj1, GT_LOAD_P(LocalView_p2_b09_00_0027a7e8_obj1, frame.slot_30[0])->ptr_0)->ptr_30)(GT_LOAD_P(LocalView_p2_b09_00_0027a7e8_obj1, frame.slot_30[0]), value);
    FUN_002579ec(frame.slot_30);
    FUN_ec66_0027a6e0(value, object2, value3);
  }
  return;
}
