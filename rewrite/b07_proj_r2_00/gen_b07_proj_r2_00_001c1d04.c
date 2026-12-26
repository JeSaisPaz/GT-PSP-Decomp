/* GT PSP EBOOT 0x001c1d04 - leaf helper */
#include "b07_proj_r2_00.h"
u32 gen_b07_proj_r2_00_001c1d04(u32 value, Arg1Object_17a9cf *value2, u32 value3)
{
  Frame_001c1d04 frame;
  void *aux_ptr;
  FUN_001b0108(value);
  aux_ptr = GT_LOAD_P(void, value2->voidptr_3c);
  if (aux_ptr == 0)
  {
    FUN_00257b7c(gen_str_004a2384);
  }
  FUN_00265654(frame.slot_20, value3);
  FUN_3b2c_00277fd0(aux_ptr, value, frame.slot_20);
  FUN_00265d68(frame.slot_20);
  return value;
}
