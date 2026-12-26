/* GT PSP EBOOT 0x003245c8 - compute a clamped scaled size index */
#include "gen_bulk2_2c_p.h"

s32 gen_2c_p_003245c8(u32 reserved, u32 sample_index)
{
  s32 base_offset;
  base_offset = gen_callee2_00324068(gt_ptr_from_u32(reserved), sample_index);
  if (0x8000 < sample_index)
  {
    sample_index = 0x8000;
  }
  return (((((base_offset * 4) + 2U) / 3) + 1) * 2) + (sample_index * 5);
}
