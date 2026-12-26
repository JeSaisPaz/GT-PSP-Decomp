/* GT PSP EBOOT 0x001c0de0 - leaf helper */
#include "b07_proj_r2_00.h"
Arg0Object_6f7674 *gen_b07_proj_r2_00_001c0de0(Arg0Object_6f7674 *object, Arg1Object_2da91a *object2, s32 value3)
{
  Frame_001c0de0 frame;
  u8 word;
  u32 result;
  LocalView_b07_proj_r2_00_001c0de0_ptr *object_ptr;
  word = (((((s32) object2->s8_0) | (((s32) object2->s8_1) << 8)) | (((s32) object2->s8_2) << 0x10)) | (((s32) object2->s8_3) << 0x18)) != 0xfff7eec5;
  if (!word)
  {
    value3 = -object2->s32_4;
  }
  result = FUN_00331da0(value3);
  if (word)
  {
    FUN_5dbf_00375a88(result, object2, value3, 1);
  }
  else
  {
    FUN_00322b74(frame.slot_1850, result, object2, 1);
    FUN_00320db4(frame.slot_1850);
  }
  FUN_001e0c2c(object, 0);
  object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c0de0_ptr, object->ptr_0);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004a2340);
  }
  GT_LOAD_FN(Vcall_001c0de0_1, GT_LOAD_P(Vtable_001c0de0_ptr, object_ptr->ptr_0)->ptr_1c)(object_ptr, result, value3, 1);
  return object;
}
