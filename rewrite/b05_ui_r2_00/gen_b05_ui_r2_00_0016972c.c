/* GT PSP EBOOT 0x0016972c - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_0016972c(Arg0Object_ff3a7e *value, Arg1Object_4a082b *value2, u32 value3)
{
  Frame_0016972c frame;
  u32 *aux_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  scale_f = 0.0f;
  ratio_f = value->f32_20;
  if (0.0f < ratio_f)
  {
    value_f = (float) FUN_001a4e8c(value2);
    ratio_f = GenSubF(ratio_f, value_f);
    value->f32_20 = ratio_f;
    if (ratio_f <= scale_f)
    {
      if (value->s32_24 != 0)
      {
        FUN_00294c1c(&frame.slot_38, 1);
        aux_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_0016972c_1, frame.slot_38)->voidptr_14);
        frame.slot_40 = value3;
        thunk_FUN_6c6e_00272aac(&frame.slot_3c, &frame.slot_40);
        if (aux_ptr != (&frame.slot_3c))
        {
          FUN_70d5_00257ad8(aux_ptr, frame.slot_3c);
        }
        FUN_002579ec(&frame.slot_3c);
        FUN_0019897c(frame.slot_34, value2, value3, &value->s32_24, &frame.slot_38);
        FUN_0017383c(value2->u32_14, frame.slot_34);
        FUN_002579ec(frame.slot_34);
        FUN_002579ec(&frame.slot_38);
      }
    }
  }
  return;
}
