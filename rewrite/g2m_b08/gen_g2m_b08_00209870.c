/* GT PSP EBOOT 0x00209870 - leaf helper */
#include "g2m_b08.h"
void gen_g2m_b08_00209870(u32 *object, u32 value2, s32 value3, Arg3Object_a6b626 *object4)
{
  Frame_00209870 frame;
  s16 word;
  u32 result;
  s32 value;
  LocalView_g2m_b08_00209870_ptr *object_ptr;
  (void) value2;
  if (value3 == 0)
  {
    FUN_002097d0(&frame.slot_1c, value2);
    if (GT_LOAD_P(LocalView_g2m_b08_NestedView_00209870_1, frame.slot_1c) == 0)
    {
      FUN_00257b7c(gen_arru8_004a5574);
      word = 0x3444;
    }
    else
    {
      word = GT_LOAD_P(LocalView_g2m_b08_NestedView_00209870_1, frame.slot_1c)->s16_11e;
    }
    FUN_00281b1c(frame.slot_18, (s32) word);
    if (object != frame.slot_18)
    {
      FUN_00257ad8(object, frame.slot_18[0]);
    }
    FUN_002579ec(frame.slot_18);
    FUN_002579ec(&frame.slot_1c);
  }
  else
    if (value3 == 1)
  {
    FUN_002097d0(&frame.slot_20, value2);
    if (frame.slot_20 == 0)
    {
      FUN_00257b7c(gen_arru8_004a5574);
      object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b08_00209870_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b08_00209870_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a5484);
      value = gen_data_00000000;
    }
    else
    {
      value = object_ptr->s32_0;
    }
    result = GT_LOAD_FN(Vcall_00209870_1, GT_LOAD_P(Vtable_00209870_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    FUN_00209024(frame.slot_20, result);
    FUN_4202_002579ec(&frame.slot_20);
  }
  return;
}
