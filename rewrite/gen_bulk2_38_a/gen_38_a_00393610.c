/* GT PSP EBOOT 0x00393610 - lower a DXT1 header marker and swap its palette pairs */
#include "gen_bulk2_38_a.h"

void gen_38_a_00393610(GenObj_38_a_arg0_2b192e *value)
{
  GenObj_38_a_00393610_ptr *header;
  GenObj_38_a_00393610_ptr2 *swatch;
  s32 total_size;
  u32 swap_temp;
  s32 swap_index;

  header = GT_LOAD_P(GenObj_38_a_00393610_ptr, value->f_8);
  if ((header != 0) && (header->f_0 == 'D') && (header->f_54 == 'D') &&
      (header->f_55 == 'X') && (header->f_56 == 'T') && (header->f_57 == '1'))
  {
    header->f_0 = 'd';
    total_size = header->f_c * header->f_10;
    if (total_size < 0)
    {
      total_size = total_size + 0xf;
    }
    swatch = GT_LOAD_P(GenObj_38_a_00393610_ptr2, value->f_10);
    if (0 < (total_size >> 4))
    {
      swap_index = 0;
      do
      {
        swap_temp = swatch->f_4;
        swap_index = swap_index + 1;
        swatch->f_4 = swatch->f_0;
        swatch->f_0 = swap_temp;
        swatch = swatch + 1;
      }
      while ((total_size >> 4) != swap_index);
    }
  }
  value->f_2c = 1;
  return;
}
