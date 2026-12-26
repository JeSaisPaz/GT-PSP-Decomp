/* GT PSP EBOOT 0x001fe110 - leaf helper */
#include "b07_proj_04.h"
u32 gen_b07_proj_04_001fe110(Arg0Object_154648 *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  Frame_001fe110 frame;
  u8 *cursor;
  u32 result;
  u32 word;
  u32 *aux_ptr;
  FUN_003304e0(gen_arru8_004f1d34);
  if (value2 == '\0')
  {
    if (value->s32_108 != 0)
      goto label_1;
    cursor = GT_LOAD_P(void, value->voidptr_104);
  }
  else
  {
    cursor = GT_LOAD_P(void, value->voidptr_104);
  }
  aux_ptr = (void *) (&value->s32_108);
  if ((*((s32 *) (cursor + (-0xc)))) == 0)
  {
    thunk_FUN_00257ab8(&frame.slot_30, gen_arrs32_004f2ed8);
    if (aux_ptr != (&frame.slot_30))
    {
      FUN_70d5_00257ad8(aux_ptr, frame.slot_30);
    }
    FUN_002579ec(&frame.slot_30);
  }
  else
  {
    result = FUN_192f_001b94dc(value);
    word = value->u32_110;
    fn_str_colorbuffer_001a10a0(frame.slot_2c, result, &value->s32_104, (word & 0xf) >> 3, (word & 7) >> 2, (word & 3) >> 1);
    if (aux_ptr != frame.slot_2c)
    {
      FUN_8cdc_00257ad8(aux_ptr, frame.slot_2c[0]);
    }
    FUN_002579ec(frame.slot_2c);
  }
  label_1:
  value->u32_114 = 1;

  return FUN_0033057c(gen_arru8_004f1d34);
}
