/* GT PSP EBOOT 0x00307448 - leaf helper */
#include "gen_bulk2_2c_i.h"

u32 gen_2c_i_00307448(GenObj_2c_i_arg0_8c1e43 *value, u32 value2, u32 value3, u32 value4)
{
  GenObj_2c_i_00307448_tmp *entry;
  u32 word;
  word = value->f_c;
  entry = gen_callee_00373c14(value2, ((void *) value) + 0x20, (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18), 0x10, gen_code_00307870);
  if (entry != 0)
  {
    word = entry->f_4;
    gen_callee_00331254((((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18));
    entry->f_8 = (((value4 << 0x18) | (((value4 >> 8) & 0xff) << 0x10)) | (((value4 >> 0x10) & 0xff) << 8)) | (value4 >> 0x18);
    entry->f_4 = (((value3 << 0x18) | (((value3 >> 8) & 0xff) << 0x10)) | (((value3 >> 0x10) & 0xff) << 8)) | (value3 >> 0x18);
  }
  return (u8) (entry != 0);
}
