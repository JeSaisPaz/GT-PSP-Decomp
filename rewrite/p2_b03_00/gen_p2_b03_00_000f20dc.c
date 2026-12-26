/* GT PSP EBOOT 0x000f20dc - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f20dc(Arg0Object_1cdf76 *value)
{
  void *cursor;
  u8 *scan_ptr;
  scan_ptr = GT_LOAD_P(void, value->voidptr_c);
  if (scan_ptr != 0)
  {
    if (value->u8_14 == '\0')
    {
      value->u8_14 = 0;
      goto label_1;
    }
    cursor = scan_ptr + ((*((s32 *) (scan_ptr + (-4)))) * 0x10c);
    if (scan_ptr != cursor)
    {
      do
      {
        cursor = cursor + (-0x10c);
      }
      while (scan_ptr != cursor);
    }
    thunk_FUN_00360654(cursor + (-4));
  }
  value->u8_14 = 0;
  label_1:
  value->u32_4 = 0;

  value->u32_8 = 0;
  value->u32_c = 0;
  value->u32_10 = 0;
  return;
}
