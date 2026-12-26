/* GT PSP EBOOT 0x00326034 - leaf helper */
#include "gen_bulk2_2c_p.h"

u32 gen_2c_p_00326034(u32 value, void *value2, void *value3, void *value4)
{
  return gen_callee_00325ecc(((float) (value & 0xff)) / 255.0f, ((float) ((value >> 8) & 0xff)) / 255.0f, ((float) ((value >> 0x10) & 0xff)) / 255.0f, value2, value3, value4);
}
