/* GT PSP EBOOT 0x0016a8f0 - leaf helper */
#include "b05_ui_r2_00.h"
u32 gen_b05_ui_r2_00_0016a8f0(s32 *object, void *object2)
{
  Frame_0016a8f0 frame;
  u32 *aux_ptr;
  u8 *cursor;
  u8 *temp_ptr;
  FUN_00165244(&frame.slot_38, object2);
  if (frame.slot_38 == 0)
  {
    FUN_00257b7c(gen_str_0049e880);
  }
  FUN_001677ac(frame.slot_38, &frame.slot_34, &frame.slot_30);
  FUN_00294c1c(frame.slot_2c, 2);
  aux_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_0016a8f0_1, frame.slot_2c[0])->voidptr_14);
  FUN_00283eec(&frame.slot_3c, GenBitsF32(frame.slot_34));
  if (aux_ptr != (&frame.slot_3c))
  {
    FUN_70d5_00257ad8(aux_ptr, frame.slot_3c);
  }
  FUN_002579ec(&frame.slot_3c);
  cursor = GT_LOAD_P(void, GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_0016a8f0_1, frame.slot_2c[0])->voidptr_14);
  FUN_00283eec(&frame.slot_40, GenBitsF32(frame.slot_30));
  temp_ptr = cursor + 4;
  if (((void *) temp_ptr) != (&frame.slot_40))
  {
    FUN_70d5_00257ad8(temp_ptr, frame.slot_40);
  }
  FUN_002579ec(&frame.slot_40);
  if (((void *) object) != frame.slot_2c)
  {
    FUN_b3b3_00257ad8(object, GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_0016a8f0_1, frame.slot_2c[0]));
  }
  FUN_002579ec(frame.slot_2c);
  return FUN_4202_002579ec(&frame.slot_38);
}
