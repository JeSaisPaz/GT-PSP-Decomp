/* GT PSP EBOOT 0x0008c2ec - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0008c2ec(u32 value, u32 value2, void *value3)
{
  GenObj_front_08_0008c2ec_tmp *entry;
  u32 word;
  (void) value;
  (void) value2;
  entry = gen_callee_ecd650_0008bef0(value, value2);
  if (entry != 0)
  {
    word = entry->f_4;
    gen_callee_456417_000a2de4(value3, (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18));
  }
  return (u8) (entry != 0);
}
