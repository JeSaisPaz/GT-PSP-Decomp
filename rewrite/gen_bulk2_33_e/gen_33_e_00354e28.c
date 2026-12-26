/* GT PSP EBOOT 0x00354e28 - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_00354e28(u32 value, s32 value2, s32 value3, u32 value4)
{
  u32 state;
  u32 result;
  state = (value3 + 0x3fU) & 0xffffffc0;
  if ((gen_data_00568e84 != ((u32) value2)) || ((result = 0, state != gen_u16_00568e98)))
  {
    result = 1;
  }
  gen_u16_00568e94 = (u16) value3;
  gen_u16_00568e98 = (u16) state;
  gen_data_00568e80 = value;
  gen_data_00568e84 = value2;
  gen_u16_00568e96 = value4;
  gen_callee_00476c08(value, state, value2, result);
  return;
}
