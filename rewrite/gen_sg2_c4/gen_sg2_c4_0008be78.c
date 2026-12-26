/* GT PSP EBOOT 0x0008be78 - leaf helper */
#include "gen_sg2_c4.h"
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

u32 gen_sg2_c4_0008be78(u32 value, s32 value2)
{
  GenObj_sg2_c4_0008be78_tmp *entry;
  u32 word;
  u32 word2;
  (void) value;
  entry = gen_callee_d5a308_0008b550(value);
  word = entry->f_dc;
  word2 = *((u32 *)(__INTPTR_TYPE__) ((((((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18)) + (value2 * 0x20)) + 0x10));
  return (((word2 << 0x18) | (((word2 >> 8) & 0xff) << 0x10)) | (((word2 >> 0x10) & 0xff) << 8)) | (word2 >> 0x18);
}
