/* GT PSP EBOOT 0x0030d258 - leaf helper */
#include "gen_bulk2_2c_k.h"

u32 gen_2c_k_0030d258(u32 value)
{
  s32 state;
  GenObj_2c_k_0030d258_ptr *entry;
  u32 result;
  GenObj_2c_k_0030d258_ptr2 *entry2;
  gen_callee_00330888(gen_arru8_00543468);
  result = 0;
  entry = GT_LOAD_P(void, gen_ptr_00543460);
  if (GT_LOAD_P(void, gen_ptr_00543460) != 0)
  {
    do
    {
      entry2 = GT_LOAD_P(GenObj_2c_k_0030d258_ptr2, entry->f_0);
      state = GT_LOAD_FN(GenVfn_0030d258_1, GT_LOAD_P(GenVt_0030d258_ptr2, entry2->f_0)->f_1c)(entry2, value);
      if (state != 0)
      {
        result = GT_LOAD_FN(GenVfn_0030d258_2, GT_LOAD_P(GenVt_0030d258_ptr2, entry2->f_0)->f_28)(entry2);
        goto label_1;
      }
      entry = GT_LOAD_P(GenObj_2c_k_0030d258_ptr, entry->f_8);
    }
    while (entry != 0);
    result = 0;
  }
  label_1:
  gen_callee_00330b24(gen_arru32_00543468);

  return result;
}
