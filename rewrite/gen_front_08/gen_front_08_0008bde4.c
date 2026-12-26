/* GT PSP EBOOT 0x0008bde4 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0008bde4(void *object1)
{
  GenObj_front_08_0008bde4_tmp *entry;
  u32 word;
  entry = gen_callee_a3b244_0008b550(object1);
  word = entry->f_d8;
  return (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18);
}
