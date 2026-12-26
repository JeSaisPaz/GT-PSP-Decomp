/* GT PSP EBOOT 0x0008ca1c - leaf helper */
#include "gen_sg2_chunk4.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

s32 gen_sg2_chunk4_0008ca1c(s32 *object, s32 value2, s32 value3)
{
  GenObj_sg2_chunk4_0008ca1c_tmp *handle;
  u32 offset;
  u32 word;
  GenObj_sg2_chunk4_0008ca1c_tmp *result;
  result = (GenObj_sg2_chunk4_0008ca1c_tmp *) gen_callee_54a1af_0008b548(object);
  offset = result->f_4;
  if (((((offset & 0xff) == 0) && (((offset >> 8) & 0xff) == 0)) && (((offset >> 0x10) & 0xff) == 0)) && ((offset >> 0x18) == 0))
  {
    offset = result->f_dc;
    offset = ((((offset << 0x18) | (((offset >> 8) & 0xff) << 0x10)) | (((offset >> 0x10) & 0xff) << 8)) | (offset >> 0x18)) + (*object);
  }
  else
  {
    offset = result->f_dc;
    offset = (((offset << 0x18) | (((offset >> 8) & 0xff) << 0x10)) | (((offset >> 0x10) & 0xff) << 8)) | (offset >> 0x18);
  }
  word = result->f_4;
  result = (GenObj_sg2_chunk4_0008ca1c_tmp *)(__INTPTR_TYPE__) (offset + (value2 * 0x20));
  if (((((word & 0xff) == 0) && (((word >> 8) & 0xff) == 0)) && (((word >> 0x10) & 0xff) == 0)) && ((word >> 0x18) == 0))
  {
    offset = result->f_14;
    offset = ((((offset << 0x18) | (((offset >> 8) & 0xff) << 0x10)) | (((offset >> 0x10) & 0xff) << 8)) | (offset >> 0x18)) + (*object);
  }
  else
  {
    offset = result->f_14;
    offset = (((offset << 0x18) | (((offset >> 8) & 0xff) << 0x10)) | (((offset >> 0x10) & 0xff) << 8)) | (offset >> 0x18);
  }
  return offset + (value3 * 0x10);
}
