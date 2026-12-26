/* GT PSP EBOOT 0x001ea874 - leaf helper */
#include "g2m_b07.h"
u32 fn_str_mgraphface_001ea874(u32 *object, u32 value2, s32 value3, Arg3Object_590c9a *object4)
{
  Frame_001ea874 frame;
  s32 word;
  LocalView_g2m_b07_001ea874_ptr *object_ptr;
  u32 result;
  (void) value2;
  if (value3 < 1)
  {
    FUN_70d5_001ea140(&frame.slot_20, value2);
    if (GT_LOAD_P(LocalView_g2m_b07_NestedView_001ea874_1, frame.slot_20) == 0)
    {
      FUN_00257b7c(gen_str_004a3eb4);
      result = 0xafb303dc;
    }
    else
    {
      result = GT_LOAD_P(LocalView_g2m_b07_NestedView_001ea874_1, frame.slot_20)->u32_234;
    }
    FUN_00283eec(&frame.slot_1c, GenBitsF32(result));
    if (object != (&frame.slot_1c))
    {
      FUN_70d5_00257ad8(object, frame.slot_1c);
    }
    FUN_002579ec(&frame.slot_1c);
    return FUN_002579ec(&frame.slot_20);
  }
  else
  {
    FUN_70d5_001ea140(frame.slot_18, value2);
    if (GT_LOAD_P(LocalView_g2m_b07_NestedView_001ea874_1, frame.slot_18[0]) == 0)
    {
      FUN_00257b7c(gen_str_004a3eb4);
      object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b07_001ea874_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b07_001ea874_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a3e0c);
      word = gen_data_00000000;
    }
    else
    {
      word = object_ptr->s32_0;
    }
    result = gt_fpu_bits(GT_LOAD_FN(Vcall_001ea874_1, GT_LOAD_P(Vtable_001ea874_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
    GT_LOAD_P(LocalView_g2m_b07_NestedView_001ea874_1, frame.slot_18[0])->u32_234 = result;
    return FUN_002579ec(frame.slot_18);
  }
}
