/* GT PSP EBOOT 0x00091074 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_00091074(u32 value1)
{
  GenObj_front_08_00091074_tmp *entry;
  u32 word;
  entry = gen_callee_ade456_00090b68(value1);
  word = entry->f_18;
  return (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18);
}
