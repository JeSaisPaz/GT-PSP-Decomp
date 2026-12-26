/* GT PSP EBOOT 0x0008be40 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_front_08_0008be40(GenObj_front_08_arg0_35a99d *object, s32 *object2)
{
  u32 word;
  u32 word2;
  u32 word3;
  u32 offset;
  u32 word4;
  word2 = object->f_c;
  word = object->f_0;
  word3 = ((((word2 << 0x18) | (((word2 >> 8) & 0xff) << 0x10)) | (((word2 >> 0x10) & 0xff) << 8)) | (word2 >> 0x18)) + 0xf;
  offset = word3 & 0xfffffff0;
  *object2 = ((((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18)) - offset;
  word4 = object->f_8;
  object->f_0 = (((offset << 0x18) | (((word3 >> 8) & 0xff) << 0x10)) | (((word3 >> 0x10) & 0xff) << 8)) | (word3 >> 0x18);
  return offset + ((((word4 << 0x18) | (((word4 >> 8) & 0xff) << 0x10)) | (((word4 >> 0x10) & 0xff) << 8)) | (word4 >> 0x18));
}
