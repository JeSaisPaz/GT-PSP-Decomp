/* GT PSP EBOOT 0x001ffc80 - leaf helper */
#include "p2r5_b07_01.h"
void p2r5_p2r5_b07_01_001ffc80(void *value, s32 value2, Arg2Object_5c3c5e *object3)
{
  LocalView_p2r5_b07_01_001ffc80_ptr *object_ptr;
  u32 result;
  object_ptr = GT_LOAD_P(LocalView_p2r5_b07_01_001ffc80_ptr, object3->ptr_0);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004a4d38);
  }
  result = gt_fpu_bits(GT_LOAD_FN(Vcall_001ffc80_1, GT_LOAD_P(Vtable_001ffc80_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
  *((u32 *) ((value + 0x20) + (value2 * 4))) = result;
  return;
}
