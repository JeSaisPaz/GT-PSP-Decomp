/* GT PSP EBOOT 0x00090e8c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00090e8c(s32 *object, u32 value2)
{
  GenObj_front_08_00090e8c_tmp *entry;
  if ((*object) != 0)
  {
    entry = gen_callee_58ef51_00090b60(*object);
    entry->f_18 = (((value2 << 0x18) | (((value2 >> 8) & 0xff) << 0x10)) | (((value2 >> 0x10) & 0xff) << 8)) | (value2 >> 0x18);
  }
  return;
}
