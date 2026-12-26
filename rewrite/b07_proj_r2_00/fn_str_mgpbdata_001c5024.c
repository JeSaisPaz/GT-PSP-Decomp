/* GT PSP EBOOT 0x001c5024 - leaf helper */
#include "b07_proj_r2_00.h"
void fn_str_mgpbdata_001c5024(Arg0Object_7e4222 *value, u32 *object2, u32 *object3)
{
  Frame_001c5024 frame;
  void *aux_ptr;
  s32 state;
  u32 *temp_ptr;
  LocalView_b07_proj_r2_00_001c5024_tmp3 *object_ptr;
  FUN_003304e0(gen_arru8_004f0e98);
  aux_ptr = fn_str_undefined_00345634(gen_data_00565524);
  FUN_4a7a_0033367c(frame.slot_a8, 0x80, gen_str_004a2664, *object2, aux_ptr, *object3);
  object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c5024_tmp3, value->ptr_54);
  do
  {
    if ((((void *) value) + 0x4c) == object_ptr)
    {
      label_1:
      FUN_73c9_0033057c(gen_arru8_004f0e98);

      return;
    }
    FUN_00384f44(&frame.slot_ac, &object_ptr->voidptr_10);
    aux_ptr = FUN_91c7_00331f60(frame.slot_a8);
    state = FUN_003fc8dc(&frame.slot_ac, frame.slot_a8, 0xffffffff, aux_ptr);
    if (state != (-1))
    {
      temp_ptr = (void *) (GT_LOAD_P(u8, frame.slot_ac) + (-0xc));
      if ((temp_ptr != gen_arru32_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_ac) + (-4), 0xffffffff), state < 1)))
      {
        FUN_0038142c(temp_ptr, frame.slot_af);
      }
      thunk_FUN_1a9a_00257a78(&frame.slot_ac, ((void *) object_ptr) + 0x14);
      if (GT_LOAD_P(u8, frame.slot_ac) == 0)
      {
        FUN_00257b7c(gen_str_004a238c);
      }
      FUN_001ecafc(GT_LOAD_P(u8, frame.slot_ac));
      object_ptr = FUN_0035b444(object_ptr, ((void *) value) + 0x4c);
      FUN_002579ec(((void *) object_ptr) + 0x14);
      temp_ptr = (void *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_10)) + (-0xc));
      if ((temp_ptr != gen_arru32_00570fd0) && ((state = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_10)) + (-4)), 0xffffffff), state < 1)))
      {
        FUN_0038142c(temp_ptr, &frame.slot_b0);
      }
      thunk_FUN_00331254(object_ptr, 0x18, 4);
      value->s32_5c = value->s32_5c + (-1);
      FUN_002579ec(&frame.slot_ac);
      goto label_1;
    }
    object_ptr = gt_ptr_from_u32((u32) FUN_0035b100(object_ptr));
    temp_ptr = (void *) (GT_LOAD_P(u8, frame.slot_ac) + (-0xc));
    if (temp_ptr != gen_arru32_00570fd0)
    {
      state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_ac) + (-4), 0xffffffff);
      if (state < 1)
      {
        FUN_0038142c(temp_ptr, frame.slot_af);
      }
    }
  }
  while (1);
}
