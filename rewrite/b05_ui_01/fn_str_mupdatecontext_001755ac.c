/* GT PSP EBOOT 0x001755ac - leaf helper */
#include "b05_ui_01.h"
u32 fn_str_mupdatecontext_001755ac(u8 *object, void *object2)
{
  Frame_001755ac frame;
  u32 *aux_ptr;
  FUN_00174000(&frame.slot_3c, object2);
  if (frame.slot_3c == 0)
  {
    FUN_00257b7c(gen_str_0049ef94);
  }
  FUN_001732f4(frame.slot_3c, &frame.slot_38, &frame.slot_34, &frame.slot_30, &frame.slot_2c);
  FUN_00294c1c(frame.slot_28, 4);
  aux_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_b05_ui_01_NestedView_001755ac_1, frame.slot_28[0])->voidptr_14);
  FUN_00283eec(&frame.slot_40, GenBitsF32(frame.slot_38));
  if (aux_ptr != (&frame.slot_40))
  {
    FUN_70d5_00257ad8(aux_ptr, frame.slot_40);
  }
  FUN_002579ec(&frame.slot_40);
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_b05_ui_01_NestedView_001755ac_1, frame.slot_28[0])->voidptr_14)) + 4);
  FUN_00283eec(&frame.slot_44, GenBitsF32(frame.slot_34));
  if (aux_ptr != (&frame.slot_44))
  {
    FUN_70d5_00257ad8(aux_ptr, frame.slot_44);
  }
  FUN_002579ec(&frame.slot_44);
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_b05_ui_01_NestedView_001755ac_1, frame.slot_28[0])->voidptr_14)) + 8);
  FUN_00283eec(&frame.slot_48, GenBitsF32(frame.slot_30));
  if (aux_ptr != (&frame.slot_48))
  {
    FUN_70d5_00257ad8(aux_ptr, frame.slot_48);
  }
  FUN_002579ec(&frame.slot_48);
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_b05_ui_01_NestedView_001755ac_1, frame.slot_28[0])->voidptr_14)) + 0xc);
  FUN_00283eec(&frame.slot_4c, GenBitsF32(frame.slot_2c));
  if (aux_ptr != (&frame.slot_4c))
  {
    FUN_70d5_00257ad8(aux_ptr, frame.slot_4c);
  }
  FUN_002579ec(&frame.slot_4c);
  thunk_FUN_1a9a_00257a78(&frame.slot_50, frame.slot_28);
  if (((void *) object) != (&frame.slot_50))
  {
    FUN_70d5_00257ad8(object, frame.slot_50);
  }
  FUN_002579ec(&frame.slot_50);
  FUN_002579ec(frame.slot_28);
  return FUN_4202_002579ec(&frame.slot_3c);
}
