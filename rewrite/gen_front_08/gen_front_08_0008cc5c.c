/* GT PSP EBOOT 0x0008cc5c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0008cc5c(s32 *object, u32 value2)
{
  GenFrame_0008cc5c frame;
  GenObj_front_08_0008cc5c_tmp *entry;
  GenObj_front_08_0008cc5c_tmp2 *entry2;
  u32 word;
  entry = gen_callee_e970d1_0008cac0(object, value2);
  entry2 = gen_callee_ac719b_0008b548(object);
  word = entry2->f_4;
  frame.f_20 = entry->f_8;
  if (((((word & 0xff) == 0) && (((word >> 8) & 0xff) == 0)) && (((word >> 0x10) & 0xff) == 0)) && ((word >> 0x18) == 0))
  {
    word = ((((frame.f_20 << 0x18) | (((frame.f_20 >> 8) & 0xff) << 0x10)) | (((frame.f_20 >> 0x10) & 0xff) << 8)) | (frame.f_20 >> 0x18)) + (*object);
    frame.f_20 = (((word * 0x1000000) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18);
  }
  return (((frame.f_20 << 0x18) | (((frame.f_20 >> 8) & 0xff) << 0x10)) | (((frame.f_20 >> 0x10) & 0xff) << 8)) | (frame.f_20 >> 0x18);
}
