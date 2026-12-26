/* GT PSP EBOOT 0x00174e78 - leaf helper */
#include "g2m_b05.h"
void fn_str_mupdatecontext_00174e78(u8 *object, u32 value2, s32 value3, Arg3Object_6a0410 *object4)
{
  Frame_00174e78 frame;
  s32 word;
  LocalView_g2m_b05_00174e78_ptr *object_ptr;
  u32 result;
  (void) value2;
  if (value3 == 0)
  {
    FUN_00174000(frame.slot_1c, value2);
    if (GT_LOAD_P(LocalView_g2m_b05_NestedView_00174e78_1, frame.slot_1c[0]) == 0)
    {
      FUN_00257b7c(gen_str_0049ef94);
      result = 0xc22826;
    }
    else
    {
      result = GT_LOAD_P(LocalView_g2m_b05_NestedView_00174e78_1, frame.slot_1c[0])->u32_170;
    }
    FUN_00283eec(&frame.slot_20, GenBitsF32(result));
    if (((void *) object) != (&frame.slot_20))
    {
      FUN_70d5_00257ad8(object, frame.slot_20);
    }
    FUN_002579ec(&frame.slot_20);
    FUN_002579ec(frame.slot_1c);
  }
  else
    if (value3 == 1)
  {
    FUN_00174000(frame.slot_1c, value2);
    if (GT_LOAD_P(LocalView_g2m_b05_NestedView_00174e78_1, frame.slot_1c[0]) == 0)
    {
      FUN_00257b7c(gen_str_0049ef94);
      object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b05_00174e78_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b05_00174e78_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049ef84);
      word = gen_data_00000000;
    }
    else
    {
      word = object_ptr->s32_0;
    }
    result = gt_fpu_bits(GT_LOAD_FN(Vcall_00174e78_1, GT_LOAD_P(Vtable_00174e78_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
    GT_LOAD_P(LocalView_g2m_b05_NestedView_00174e78_1, frame.slot_1c[0])->u32_170 = result;
    FUN_002579ec(frame.slot_1c);
  }
  return;
}
