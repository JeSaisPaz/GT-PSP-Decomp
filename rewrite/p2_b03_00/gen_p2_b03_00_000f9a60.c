/* GT PSP EBOOT 0x000f9a60 - leaf helper */
#include "p2_b03_00.h"
u32 gen_p2_b03_00_000f9a60(void *object1)
{
  u32 *aux_ptr;
  u32 word;
  aux_ptr = FUN_000f99ac(object1);
  word = *aux_ptr;
  return (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18);
}
