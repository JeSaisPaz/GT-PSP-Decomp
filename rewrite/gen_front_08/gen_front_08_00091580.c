/* GT PSP EBOOT 0x00091580 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_00091580(u32 value1)
{
  GenObj_front_08_00091580_ptr *entry;
  u32 word;
  u32 word2;
  u32 word3;
  entry = gen_callee_ade456_00090b68(value1);
  word = entry->f_0;
  word2 = 1;
  if ((((((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18)) != 0x4d4e504c) || ((word3 = entry->f_4, ((((word3 << 0x18) | (((word3 >> 8) & 0xff) << 0x10)) | (((word3 >> 0x10) & 0xff) << 8)) | (word3 >> 0x18)) != 100)))
  {
    word2 = 0;
  }
  return word2;
}
