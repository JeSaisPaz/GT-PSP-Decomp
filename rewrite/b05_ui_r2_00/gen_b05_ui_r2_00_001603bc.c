/* GT PSP EBOOT 0x001603bc - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_001603bc(u8 *object, s32 value2, Arg2Object_a62ea0 *object3)
{
  Frame_001603bc frame;
  LocalView_b05_ui_r2_00_001603bc_ptr *object_ptr;
  if (value2 == 0)
  {
    FUN_00283eec(frame.slot_20, gen_data_004da760);
    if (((void *) object) != frame.slot_20)
    {
      FUN_8cdc_00257ad8(object, frame.slot_20[0]);
    }
    FUN_002579ec(frame.slot_20);
  }
  else
    if (value2 == 1)
  {
    object_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_001603bc_ptr, object3->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049e30c);
    }
    gen_data_004da760 = GenBitsF32(gt_fpu_bits(GT_LOAD_FN(Vcall_001603bc_1_f, GT_LOAD_P(Vtable_001603bc_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr)));
  }
  return;
}
