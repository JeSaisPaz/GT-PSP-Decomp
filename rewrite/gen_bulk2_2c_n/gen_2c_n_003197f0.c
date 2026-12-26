/* GT PSP EBOOT 0x003197f0 - leaf helper */
#include "gen_bulk2_2c_n.h"

u8 *gen_2c_n_003197f0(u32 value, u8 *object2)
{
  GenObj_2c_n_003197f0_ptr *entry;
  GenObj_2c_n_003197f0_ptr2 *entry2;
  u8 *handle;
  entry = gen_callee_00319eb4(gen_arru8_00564a94, value);
  if (((entry == 0) || ((entry2 = GT_LOAD_P(GenObj_2c_n_003197f0_ptr2, entry->f_0), entry2 == 0))) || (entry2->f_0 != 6))
  {
    if (object2 != 0)
    {
      return object2;
    }
    handle = gen_arru8_0048f2c4;
  }
  else
  {
    handle = GT_LOAD_P(void, entry2->f_8);
  }
  return handle;
}
