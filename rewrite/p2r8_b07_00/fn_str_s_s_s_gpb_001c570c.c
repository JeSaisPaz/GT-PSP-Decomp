/* GT PSP EBOOT 0x001c570c - leaf helper */
#include "p2r8_b07_00.h"
u32 fn_str_s_s_s_gpb_001c570c(void *value, void *value2, u32 *object3, u32 *object4)
{
  Frame_001c570c frame;
  u32 word;
  LocalView_p2r8_b07_00_001c570c_tmp2 *object_ptr;
  s32 state;
  s8 *aux_ptr;
  u32 data_word;
  u32 field_value = 0; /* original sets s0=0 at 0x1c57e8 before the conditions and returns it; 0 is the original default. */
  FUN_003304e0(gen_arru8_004f0e98);
  aux_ptr = fn_str_undefined_00345634(gen_data_00565524);
  FUN_4a7a_0033367c(frame.slot_a8, 0x80, gen_str_004a2664, *object3, aux_ptr, *object4);
  FUN_00381eb8(&frame.slot_ac, frame.slot_a8, frame.slot_af);
  object_ptr = FUN_003fceb8(value + 0x48, &frame.slot_ac);
  if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r8_b07_00_001c570c_tmp2, frame.slot_ac), gen_arru8_00570fd0))
  {
    FUN_0038142c(((LocalView_p2r8_b07_00_001c570c_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r8_b07_00_001c570c_tmp2, frame.slot_ac) + (-0xc))), &frame.slot_b0);
  }
  data_word = 0;
  if ((object_ptr != (value + 0x4c)) && ((field_value = 1, (&object_ptr->u32_14) != value2)))
  {
    FUN_56a5_00257ad8(value2, object_ptr->u32_14);
  }
  FUN_0033057c(gen_arru8_004f0e98);
  return field_value;
}
