/* GT PSP EBOOT 0x003072e0 - leaf helper */
#include "gen_bulk2_2c_i.h"

u32 gen_2c_i_003072e0(GenObj_2c_i_arg0_8c1e43 *value, u32 value2, u32 *object3)
{
  u32 word;
  GenObj_2c_i_003072e0_tmp2 *entry;
  word = value->f_c;
  entry = gen_callee_00373c14(value2, ((void *) value) + 0x20, (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18), 0x10, gen_code_00307870);
  word = 0;
  if (entry != 0)
  {
    if (object3 == 0)
    {
      word = entry->f_4;
    }
    else
    {
      word = entry->f_8;
      *object3 = (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18);
      word = entry->f_4;
    }
    word = (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18);
  }
  return word;
}
