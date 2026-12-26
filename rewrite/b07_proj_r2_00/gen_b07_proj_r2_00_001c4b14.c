/* GT PSP EBOOT 0x001c4b14 - leaf helper */
#include "b07_proj_r2_00.h"
Arg0Object_8c0040 *gen_b07_proj_r2_00_001c4b14(Arg0Object_8c0040 *object, u32 value2, u32 *object3)
{
  Frame_001c4b14 frame;
  s32 *aux_ptr;
  s32 state;
  s32 word;
  s32 value;
  LocalView_b07_proj_r2_00_001c4b14_ptr2 *object_ptr;
  LocalView_b07_proj_r2_00_001c4b14_ptr3 *item_ptr;
  s32 *temp_ptr;
  u32 *call_ptr;
  (void) value2;
  GT_STORE_P(frame.slot_a8[0] , gen_arru8_00570fdc);
  FUN_d155_0030c204(frame.slot_60, *object3, 1);
  aux_ptr = frame.slot_a0;
  temp_ptr = frame.slot_60;
  do
  {
    item_ptr = (void *) temp_ptr;
    object_ptr = (void *) aux_ptr;
    state = item_ptr->s32_4;
    word = item_ptr->s32_8;
    value = item_ptr->s32_c;
    object_ptr->s32_0 = item_ptr->s32_0;
    temp_ptr = ((void *) item_ptr) + 0x10;
    object_ptr->s32_4 = state;
    object_ptr->s32_8 = word;
    object_ptr->s32_c = value;
    aux_ptr = &object_ptr->s32_10;
  }
  while (temp_ptr != ((s32 *) (((u8 *) frame.slot_60) + 48)));
  state = *temp_ptr;
  word = item_ptr->s32_14;
  object_ptr->s32_18 = item_ptr->s32_18;
  object_ptr->s32_10 = state;
  object_ptr->s32_14 = word;
  if (frame.slot_a0[0] == 0)
  {
    FUN_003fcad4(&frame.slot_ac, frame.slot_a0[8], frame.slot_a0[4], frame.slot_ae);
    FUN_6c6e_003815e0(frame.slot_a8, &frame.slot_ac);
    if (((GT_LOAD_P(u8, frame.slot_ac) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_ac) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_ac) + (-0xc), &frame.slot_af);
    }
    FUN_a7cb_00331254(frame.slot_a0[8]);
    FUN_00384f44(object, frame.slot_a8);
  }
  else
  {
    GT_STORE_P(object->ptr_0 , gen_arru8_00570fdc);
  }
  call_ptr = (void *) (GT_LOAD_P(u8, frame.slot_a8[0]) + (-0xc));
  if ((call_ptr != gen_arru32_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_a8[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(call_ptr, &frame.slot_b0);
  }
  return object;
}
