/* GT PSP EBOOT 0x000f5420 - leaf helper */
#include "p2r9g_b03_00.h"
void *p2r9g_p2r9g_b03_00_000f5420(Arg0Object_3bf5b3 *value, Arg1Object_5f5451 *value2, u32 value3, u32 value4, u32 value5)
{
  u8 *src = (u8 *) value2;
  (void) value3;
  (void) value4;
  (void) value5;
  GenStoreLE(&value->voidptr_24, 0, 4, GenLoadLE(src, 0, 4));
  GenStoreLE(&value->u32_28, 0, 4, GenLoadLE(src, 4, 4));
  return src + 8;
}
