/* GT PSP EBOOT 0x003fe3bc - leaf helper */
#include "gen_bulk2_3d_m.h"

void gen_3d_m_003fe3bc(GenObj_3d_m_arg0_30b5b8 *value, u32 value2)
{
  value->f_14c = (value->f_14c & 0xffffffef) | ((value2 & 1) << 4);
  return;
}
