/* GT PSP EBOOT 0x001722f4 - leaf helper */
#include "b05_ui_01.h"
void *gen_b05_ui_01_001722f4(void *value, Arg1Object_0e669a *object2)
{
  Frame_001722f4 frame;
  u32 *aux_ptr;
  u8 *cursor;
  u8 *temp_ptr;
  FUN_00294c1c(frame.slot_28, 2);
  aux_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_b05_ui_01_NestedView_001722f4_1, frame.slot_28[0])->voidptr_14);
  FUN_c667_00283eec(&frame.slot_2c, object2->f32_0);
  if (aux_ptr != (&frame.slot_2c))
  {
    FUN_70d5_00257ad8(aux_ptr, frame.slot_2c);
  }
  FUN_002579ec(&frame.slot_2c);
  cursor = GT_LOAD_P(void, GT_LOAD_P(LocalView_b05_ui_01_NestedView_001722f4_1, frame.slot_28[0])->voidptr_14);
  FUN_c667_00283eec(&frame.slot_30, object2->f32_4);
  temp_ptr = cursor + 4;
  if (((void *) temp_ptr) != (&frame.slot_30))
  {
    FUN_70d5_00257ad8(temp_ptr, frame.slot_30);
  }
  FUN_002579ec(&frame.slot_30);
  thunk_FUN_00257a78(value, frame.slot_28);
  FUN_002579ec(frame.slot_28);
  return value;
}
