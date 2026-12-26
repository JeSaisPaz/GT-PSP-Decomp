/* GT PSP EBOOT 0x0008cb20 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0008cb20(void *object1, u32 value2)
{
  u32 *handle;
  u32 word;
  handle = gen_callee_e970d1_0008cac0(object1, value2);
  word = *handle;
  return (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18);
}
