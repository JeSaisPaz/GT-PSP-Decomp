/* GT PSP EBOOT 0x003fe370 - leaf helper */
#include "gen_bulk2_3d_m.h"

u32 gen_3d_m_003fe370(GenObj_3d_m_arg0_30b5b8 *value)
{
  return (value->f_14c & 7) >> 2;
}
