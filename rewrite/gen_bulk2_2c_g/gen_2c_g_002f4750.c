/* GT PSP EBOOT 0x002f4750 - leaf helper */
#include "gen_bulk2_2c_g.h"

u32 gen_2c_g_002f4750(GenObj_2c_g_arg0_91101b *value)
{
  GenFrame_002f4750 frame;
  s32 state;
  GenObj_2c_g_002f4750_fval *entry;
  if ((value->f_7 != '\0') && ((state =     gen_callee_003503b4((u8) value->f_7, GT_LOAD_P(void, value->f_28)), state == 0)))
  {
    return 0;
  }
  entry = GT_LOAD_P(GenObj_2c_g_002f4750_fval, value->f_2c);
  if ((entry != 0) && (entry->f_18 != 0.0f))
  {
    gen_callee_003566f0(&frame.f_20, gen_arru8_0048ea5c);
    frame.f_20 = frame.f_20 - entry->f_0;
    frame.f_1c = frame.f_1c - entry->f_4;
    frame.f_18 = frame.f_18 - entry->f_8;
    if ((__builtin_sqrtf(((frame.f_20 * frame.f_20) + (frame.f_1c * frame.f_1c)) + (frame.f_18 * frame.f_18)) * entry->f_18) < (((frame.f_20 * entry->f_c) + (frame.f_1c * entry->f_10)) + (frame.f_18 * entry->f_14)))
    {
      return 0;
    }
  }
  return 1;
}
