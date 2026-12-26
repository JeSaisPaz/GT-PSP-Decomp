/* GT PSP EBOOT 0x0008bc14 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0008bc14(GenObj_front_08_arg0_1db263 *value)
{
  u32 word;
  word = value->f_8;
  return (u8) (((((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18)) == 100);
}
