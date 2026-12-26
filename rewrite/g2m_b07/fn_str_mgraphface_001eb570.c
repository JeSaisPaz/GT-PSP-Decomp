/* GT PSP EBOOT 0x001eb570 - leaf helper */
#include "g2m_b07.h"
void fn_str_mgraphface_001eb570(u32 *object, u32 value2, s32 value3, Arg3Object_92f108 *object4)
{
  Frame_001eb570 frame;
  u32 result;
  s32 state;
  LocalView_g2m_b07_001eb570_ptr *object_ptr;
  if (value3 < 1)
  {
    FUN_001ea140(&frame.slot_3c, value2);
    if (GT_LOAD_P(LocalView_g2m_b07_NestedView_001eb570_1, frame.slot_3c) == 0)
    {
      FUN_00257b7c(gen_str_004a3eb4);
      result = 0x27b50050;
    }
    else
    {
      result = GT_LOAD_P(LocalView_g2m_b07_NestedView_001eb570_1, frame.slot_3c)->u32_230;
    }
    result = FUN_0031c968(gen_arru32_004f186c, result);
    FUN_00381eb8(&frame.slot_38, result, frame.slot_3e);
    FUN_002692d4(&frame.slot_34, &frame.slot_38);
    if (object != (&frame.slot_34))
    {
      FUN_70d5_00257ad8(object, frame.slot_34);
    }
    FUN_002579ec(&frame.slot_34);
    if (((GT_LOAD_P(u8, frame.slot_38) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_38) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_38) + (-0xc), &frame.slot_40);
    }
    FUN_002579ec(&frame.slot_3c);
  }
  else
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b07_001eb570_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a3e0c);
      state = gen_data_00000000;
    }
    else
    {
      state = object_ptr->s32_0;
    }
    GT_LOAD_FN(Vcall_001eb570_1, GT_LOAD_P(Vtable_001eb570_ptr, object_ptr->ptr_0)->ptr_c)(frame.slot_2c, object_ptr);
    FUN_70d5_001ea140(&frame.slot_30, value2);
    if (GT_LOAD_P(LocalView_g2m_b07_NestedView_001eb570_1, frame.slot_30) == 0)
    {
      FUN_6c6e_00257b7c(gen_str_004a3eb4, GT_LOAD_P(u8, frame.slot_2c[0]));
    }
    result = FUN_0031ca54(gen_arru8_004f186c, GT_LOAD_P(u8, frame.slot_2c[0]), 0xffffffff);
    GT_LOAD_P(LocalView_g2m_b07_NestedView_001eb570_1, frame.slot_30)->u32_230 = result;
    FUN_002579ec(&frame.slot_30);
    if (((GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_2c[0]) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc), &frame.slot_3f);
    }
  }
  return;
}
