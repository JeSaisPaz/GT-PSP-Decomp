/* GT PSP EBOOT 0x003f5270 - leaf helper */
#include "gen_bulk2_3d_k.h"

u64 gen_3d_k_003f5270(s32 value)
{
  s32 state;
  if (value < 0x10000000)
  {
    if (value < 1)
      goto label_1;
  }
  else
  {
    value = 0xfffffff;
  }
  do
  {
    state = gen_callee_003604bc(value << 3, gen_arru8_00491ef4);
    if (state != 0)
      goto label_2;
    value = value / 2;
  }
  while (0 < value);
  label_1:
  state = 0;

  value = 0;
  label_2:
  return (((u64) value) << 32) | ((u32) state);

}
