/* GT PSP EBOOT 0x00318590 - leaf helper */
#include "gen_bulk2_2c_m.h"

u64 gen_2c_m_00318590(GenObj_2c_m_arg0_ea605d *value, u32 value2, u32 value3, s32 value4)
{
  GenFrame_00318590 frame;
  u8 word;
  u32 offset;
  s32 state;
  (void) value2;
  gen_callee_00324d34(frame.f_60);
  gen_callee_00330d40(((void *) value) + 4);
  if (value4 < 1)
  {
    if (value4 == 0)
    {
      if (value3 != 0)
      {
        state = value->f_14;
        goto label_1;
      }
      offset = value->f_10;
    }
    else
    {
      offset = value->f_10;
    }
    value3 = offset - value3;
    value4 = (value->f_14 - value4) - ((u32) (offset < value3));
    state = value->f_14;
  }
  else
  {
    state = value->f_14;
  }
  label_1:
  word = 0;

  if ((state < value4) || ((state == value4) && (value->f_10 < value3)))
  {
    frame.f_34 = value->f_18;
    word = 1;
    GT_STORE_P(value->f_18_ptr , (void *) frame.f_60);
    frame.f_30 = value3;
    frame.f_2c = value4;
  }
  gen_callee_00330d80(((void *) value) + 4);
  if (word)
  {
    gen_callee_00324cd4(frame.f_60);
  }
  gen_callee_00324be0(frame.f_60);
  return (((u64) value4) << 32) | ((u32) value3);
}
