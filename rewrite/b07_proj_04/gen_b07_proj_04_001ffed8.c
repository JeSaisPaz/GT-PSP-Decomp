/* GT PSP EBOOT 0x001ffed8 - leaf helper */
#include "b07_proj_04.h"
Arg0Object_873679 *gen_b07_proj_04_001ffed8(Arg0Object_873679 *object, Arg1Object_ec1fab *object2)
{
  Frame_001ffed8 frame;
  s32 state;
  LocalView_b07_proj_04_001ffed8_ptr *object_ptr;
  u32 *aux_ptr;
  s32 offset;
  s32 status;
  u32 result;
  object->f32_0 = GenBitsF32((u32) 0x3f800000);
  object->u32_10 = 0xffffffff;
  object->f32_c = GenBitsF32((u32) 0x3f800000);
  object->f32_8 = GenBitsF32((u32) 0x3f800000);
  object->f32_4 = GenBitsF32((u32) 0x3f800000);
  object_ptr = GT_LOAD_P(LocalView_b07_proj_04_001ffed8_ptr, object2->ptr_0);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004a4d38);
  }
  state = GT_LOAD_FN(Vcall_001ffed8_1, GT_LOAD_P(Vtable_001ffed8_ptr, object_ptr->ptr_0)->ptr_7c)(object_ptr);
  if (state != 0)
  {
    aux_ptr = (void *) object;
    offset = 0;
    do
    {
      object_ptr = GT_LOAD_P(LocalView_b07_proj_04_001ffed8_ptr, object2->ptr_0);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a4d38);
      }
      status = offset + 1;
      GT_LOAD_FN(Vcall_001ffed8_2, GT_LOAD_P(Vtable_001ffed8_ptr, object_ptr->ptr_0)->ptr_84)(frame.slot_40, object_ptr, offset);
      object_ptr = GT_LOAD_P(LocalView_b07_proj_04_001ffed8_ptr, frame.slot_40[0]);
      if (GT_LOAD_P(LocalView_b07_proj_04_001ffed8_ptr, frame.slot_40[0]) == 0)
      {
        FUN_00257b7c(gen_str_004a4d38);
      }
      result = gt_fpu_bits(GT_LOAD_FN(Vcall_001ffed8_3, GT_LOAD_P(Vtable_001ffed8_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
      *aux_ptr = result;
      FUN_002579ec(frame.slot_40);
      aux_ptr = (u32 *) (((u8 *) aux_ptr) + 4);
      offset = status;
    }
    while (state != status);
  }
  return object;
}
