/* GT PSP EBOOT 0x002f5d84 - leaf helper */
#include "gen_bulk2_2c_g.h"

GenObj_2c_g_002f5d84_tmp *gen_2c_g_002f5d84(GenObj_2c_g_arg0_bfe936 *value, u32 value2)
{
  GenFrame_002f5d84 frame;
  GenObj_2c_g_002f5d84_tmp *entry;
  GenObj_2c_g_002f5d84_ptr *entry2;
  s32 *handle;
  entry = GT_LOAD_P(GenObj_2c_g_002f5d84_tmp, value->f_54);
  if (((entry == 0) || ((handle = ((void *) entry) + (((u32) value->f_2a) * 4), frame.f_20[0] = value2, entry2 = gen_callee_0043e2ac(entry, handle, frame.f_20), ((void *) handle) == entry2))) || ((entry = GT_LOAD_P(GenObj_2c_g_002f5d84_tmp, entry2->f_0), entry->f_4 != frame.f_20[0])))
  {
    entry = 0;
  }
  return entry;
}
