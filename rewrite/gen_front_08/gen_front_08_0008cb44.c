/* GT PSP EBOOT 0x0008cb44 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_front_08_0008cb44(s32 *object, s32 value2)
{
  GenObj_front_08_0008cb44_tmp *entry;
  u32 offset;
  u32 word;
  entry = gen_callee_76d066_0008b548(object);
  offset = entry->f_4;
  word = entry->f_f4;
  if (((((offset & 0xff) == 0) && (((offset >> 8) & 0xff) == 0)) && (((offset >> 0x10) & 0xff) == 0)) && ((offset >> 0x18) == 0))
  {
    offset = ((((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18)) + (*object);
  }
  else
  {
    offset = (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18);
  }
  return offset + (value2 * 0x10);
}
