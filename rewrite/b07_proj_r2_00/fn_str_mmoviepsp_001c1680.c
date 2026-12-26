/* GT PSP EBOOT 0x001c1680 - leaf helper */
#include "b07_proj_r2_00.h"
void *fn_str_mmoviepsp_001c1680(void *value, u32 value2)
{
  Frame_001c1680 frame;
  FUN_0020ee38(frame.slot_20);
  if (GT_LOAD_P(LocalView_b07_proj_r2_00_001c1680_obj1, frame.slot_20[0]) == 0)
  {
    FUN_00257b7c(gen_str_004a236c);
  }
  GT_LOAD_FN(Vcall_001c1680_1, GT_LOAD_P(Vtable_001c1680_obj1, GT_LOAD_P(LocalView_b07_proj_r2_00_001c1680_obj1, frame.slot_20[0])->ptr_0)->ptr_1c)(GT_LOAD_P(LocalView_b07_proj_r2_00_001c1680_obj1, frame.slot_20[0]), value2);
  thunk_FUN_00257a78(value, frame.slot_20);
  FUN_002579ec(frame.slot_20);
  return value;
}
