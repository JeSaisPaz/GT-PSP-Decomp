/* GT PSP EBOOT 0x0008e114 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0008e114(s32 value)
{
  GenObj_front_08_0008e114_tmp *entry;
  u32 word;
  entry = gen_callee_d5a308_0008b550(value + 8);
  word = entry->f_c;
  return (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18);
}
