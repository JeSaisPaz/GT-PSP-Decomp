/* GT PSP EBOOT 0x000f99ac - leaf helper */
#include "p2r9g_b03_00.h"
u32 p2r9g_p2r9g_b03_00_000f99ac(Arg0Object_4a082b *value)
{
  u32 word;
  u32 data_word;
  word = value->u32_14;
  data_word = *((u32 *) ((__INTPTR_TYPE__) (((((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18)) + (gen_data_004e5ef8 * 4))));
  return (((data_word << 0x18) | (((data_word >> 8) & 0xff) << 0x10)) | (((data_word >> 0x10) & 0xff) << 8)) | (data_word >> 0x18);
}
