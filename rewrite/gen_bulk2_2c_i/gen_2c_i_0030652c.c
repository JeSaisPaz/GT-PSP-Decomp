/* GT PSP EBOOT 0x0030652c - leaf helper */
#include "gen_bulk2_2c_i.h"

u32 gen_2c_i_0030652c(void *value, GenObj_2c_i_arg1_6895b0 *value2, s32 value3)
{
  GenFrame_0030652c frame;
  GenObj_2c_i_0030652c_ptr *entry;
  s32 state;
  if (value3 == 0)
  {
    value3 = gen_data_004dca24;
  }
  entry = gen_callee_00306458(value, value3);
  if (entry != 0)
  {
    if (value3 == 1)
    {
      return 1;
    }
    if (value3 == 5)
    {
      frame.f_30[3] = value2->f_78;
      frame.f_20 = (u32) ((((u32) (((u32) value2->f_56) & 255)) << 8) | (((u32) (value2->f_7c == 1)) & 255));
      frame.f_30[1] = 0;
      frame.f_30[2] = 0;
      frame.f_1c = 0;
      frame.f_30[0] = value2->f_70 << 0x10;
      state = GT_LOAD_FN(GenVfn_0030652c_1, GT_LOAD_P(GenVt_0030652c_ptr, entry->f_0)->f_10)(entry, frame.f_30, gt_ptr_from_u32(*((u32 *) (((void *) value2) + 0x78))), gt_ptr_from_u32(*((u8 *) (((void *) value2) + 0x56))), entry);
      if (state != 0)
      {
        return 1;
      }
    }
  }
  return 0;
}
