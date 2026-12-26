/* GT PSP EBOOT 0x001ea1e0 - leaf helper */
#include "g2m_b07.h"
u32 fn_str_mgraphface_001ea1e0(u32 value, u32 value2, s32 value3, u32 value4)
{
  Frame_001ea1e0 frame;
  void *aux_ptr;
  u32 result;
  s32 *temp_ptr;
  (void) value;
  (void) value2;
  FUN_001ea140(frame.slot_1c, value2);
  if (0 < value3)
  {
    FUN_002409b8(&frame.slot_20, value4);
    if (GT_LOAD_P(LocalView_g2m_b07_NestedView_001ea1e0_1, frame.slot_20) == 0)
    {
      FUN_00257b7c(gen_str_004a3eac);
      temp_ptr = 0;
    }
    else
    {
      temp_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g2m_b07_NestedView_001ea1e0_1, frame.slot_20)->voidptr_14);
    }
    FUN_002579ec(&frame.slot_20);
    aux_ptr = (void *) GT_LOAD_P(LocalView_g2m_b07_NestedView_001ea1e0_2, frame.slot_1c[0]);
    if (temp_ptr != 0)
    {
      if ((*temp_ptr) != 0x544e504d)
      {
        return FUN_002579ec(frame.slot_1c);
      }
      if (GT_LOAD_P(LocalView_g2m_b07_NestedView_001ea1e0_2, frame.slot_1c[0]) == 0)
      {
        FUN_00257b7c(gen_str_004a3eb4);
      }
      FUN_001e9a30(aux_ptr, (s32 *) (((u8 *) temp_ptr) + 8));
    }
  }
  aux_ptr = (void *) GT_LOAD_P(LocalView_g2m_b07_NestedView_001ea1e0_2, frame.slot_1c[0]);
  if (GT_LOAD_P(LocalView_g2m_b07_NestedView_001ea1e0_2, frame.slot_1c[0]) == 0)
  {
    FUN_00257b7c(gen_str_004a3eb4);
  }
  if (GT_LOAD_P(LocalView_g2m_b07_NestedView_001ea1e0_2, frame.slot_1c[0]) == 0)
  {
    FUN_00257b7c(gen_str_004a3eb4);
    result = 0xc0dcdc7;
  }
  else
  {
    result = GT_LOAD_P(LocalView_g2m_b07_NestedView_001ea1e0_2, frame.slot_1c[0])->u32_264;
  }
  FUN_001e9edc(aux_ptr, result);
  return FUN_002579ec(frame.slot_1c);
}
