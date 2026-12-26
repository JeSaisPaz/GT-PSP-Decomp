/* GT PSP EBOOT 0x001c32a0 - leaf helper */
#include "p2r5_b07_00.h"
void *p2r5_p2r5_b07_00_001c32a0(Arg0Object_004137 *value, void *value2)
{
  void *cursor;
  void *scan_ptr;
  if (value->s32_2c != 0)
  {
    cursor = FUN_003fcc10(value->s32_2c, value2);
    if (cursor != (GT_LOAD_P(void, value->voidptr_2c) + 4))
    {
      return cursor + 0x14;
    }
  }
  scan_ptr = FUN_a011_003fcc10(((void *) value) + 0x14, value2);
  cursor = 0;
  if ((((void *) value) + 0x18) != scan_ptr)
  {
    cursor = scan_ptr + 0x14;
  }
  return cursor;
}
