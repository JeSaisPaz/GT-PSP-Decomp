/* GT PSP EBOOT 0x0008ccc8 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008ccc8(void *value)
{
  GenObj_front_08_0008ccc8_tmp *entry;
  u32 result;
  GenObj_front_08_0008ccc8_tmp3 *entry2;
  u32 result2;
  s32 offset;
  entry = gen_callee_76d066_0008b548(value);
  for (offset = 0; result2 = entry->f_e8, offset < ((s32) ((((result2 << 0x18) | (((result2 >> 8) & 0xff) << 0x10)) | (((result2 >> 0x10) & 0xff) << 8)) | (result2 >> 0x18))); offset = offset + 1)
  {
    result = gen_callee_92466d_0008cc5c(value, offset);
    entry2 = gen_callee_bb5930_0008cac0(value, offset);
    result2 = gen_callee_2fd9a8_00091098(result);
    entry2->f_4 = (((result2 << 0x18) | (((result2 >> 8) & 0xff) << 0x10)) | (((result2 >> 0x10) & 0xff) << 8)) | (result2 >> 0x18);
    result2 = gen_callee_5c7dc5_000910bc(result);
    entry2->f_c = (((result2 << 0x18) | (((result2 >> 8) & 0xff) << 0x10)) | (((result2 >> 0x10) & 0xff) << 8)) | (result2 >> 0x18);
    result2 = gen_callee_70df70_00091074(result);
    entry2->f_10 = (((result2 << 0x18) | (((result2 >> 8) & 0xff) << 0x10)) | (((result2 >> 0x10) & 0xff) << 8)) | (result2 >> 0x18);
  }

  return;
}
