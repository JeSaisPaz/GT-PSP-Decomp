/* GT PSP EBOOT 0x00395550 - basic_string::rfind(char, size_type) */
#include "gen_bulk2_38_a.h"

s32 gen_38_a_00395550(GenObj_38_a_arg0_9eba0d *string, s8 needle, u32 max_index)
{
  const s8 *characters;
  s32 length;
  u32 start_index;
  s32 scan_index;

  characters = (const s8 *)GT_LOAD_P(void, string->f_0);
  length = *((const s32 *)(const void *)characters - 3);
  if (length == 0)
  {
    return -1;
  }
  start_index = (u32)(length - 1);
  if (max_index < start_index)
  {
    start_index = max_index;
  }
  for (scan_index = (s32)start_index; scan_index >= 0; scan_index--)
  {
    if (characters[scan_index] == needle)
    {
      return scan_index;
    }
  }
  return -1;
}
