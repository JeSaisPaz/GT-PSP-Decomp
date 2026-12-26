/* GT PSP EBOOT 0x00314bf0 - leaf helper */
#include "gen_bulk2_2c_l.h"

u32 gen_2c_l_00314bf0(GenObj_2c_l_arg0_678444 *object, GenObj_2c_l_arg1_f56df3 *object2)
{
  s32 *handle;
  GenObj_2c_l_00314bf0_ptr2 *entry;
  entry = GT_LOAD_P(GenObj_2c_l_00314bf0_ptr2, object->f_0);
  handle = GT_LOAD_P(void, object2->f_0);
  if (((void *) entry) == handle)
  {
    GT_LOAD_FN(GenVfn_00314bf0_1, GT_LOAD_P(GenVt_00314bf0_ptr2, entry->f_0)->f_20)(entry, object->f_4, object2->f_4, object2);
  }
  return (u8) (((void *) entry) == handle);
}
