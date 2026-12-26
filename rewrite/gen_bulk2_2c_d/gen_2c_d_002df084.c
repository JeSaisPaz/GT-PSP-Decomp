/* GT PSP EBOOT 0x002df084 - leaf helper */
#include "gen_bulk2_2c_d.h"

u32 gen_2c_d_002df084(GenObj_2c_d_arg0_ae2686 *value, s32 value2)
{
  return (u8) (*((u8 *) (GT_LOAD_P(void, value->f_48) + value2)));
}
