/* GT PSP EBOOT 0x0032a13c - binary-search two parallel 12-byte range tables */
#include "gen_bulk2_2c_r.h"

typedef struct {
    u32 lower_guard;
    u8 rest[8];
} RangeTableEntry_0032a13c;

u32 gen_2c_r_0032a13c(u32 key)
{
  u32 lower_bound;
  u32 middle_index;
  u32 upper_bound;
  const RangeTableEntry_0032a13c *starts = (const RangeTableEntry_0032a13c *)(const void *)gen_arru32_00564dc4;
  const RangeTableEntry_0032a13c *ends = (const RangeTableEntry_0032a13c *)(const void *)gen_arru32_00564dc8;

  lower_bound = 0xffffffff;
  if (0 < ((s32)gen_s32_00564d88))
  {
    lower_bound = 0;
    middle_index = gen_data_00564d88;
    upper_bound = gen_data_00564d88;
    while (1)
    {
      middle_index = ((s32)middle_index) >> 1;
      if (key < starts[(s32) middle_index].lower_guard)
      {
        upper_bound = middle_index;
      }
      else
      {
        lower_bound = middle_index + 1;
        if (key < ends[(s32) middle_index].lower_guard)
        {
          return middle_index;
        }
      }
      if (((s32)upper_bound) <= ((s32)lower_bound))
      {
        break;
      }
      middle_index = upper_bound + lower_bound;
    }
    lower_bound = ~lower_bound;
  }
  return lower_bound;
}
