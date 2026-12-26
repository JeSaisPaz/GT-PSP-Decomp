/* GT PSP EBOOT 0x002fd680 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_2c_retry_002fd680(GenObj_2c_retry_arg0_2ef3c9 *value, s32 *object2)
{
  GenFrame_002fd680 frame;
  GenObj_2c_retry_002fd680_ptr *entry;
  s32 offset;
  entry = (void *) GT_LOAD_P(void, value->f_ac_ptr);
  GT_STORE_P(frame.f_20[0] , (void *) object2);
  if (entry == GT_LOAD_P(void, value->f_b0))
  {
    gen_callee_46addc_004435c8(((void *) value) + 0xa8, entry, frame.f_20);
  }
  else
  {
    if (entry == 0)
    {
      offset = 0;
    }
    else
    {
      GT_STORE_P(entry->f_0 , object2);
      offset = value->f_ac;
    }
    value->f_ac = offset + 4;
  }
  return GT_LOAD_FN(GenVfn_002fd680_1, GT_LOAD_P(GenVt_002fd680_obj1, GT_LOAD_P(GenObj_2c_retry_002fd680_obj1, frame.f_20[0])->f_0)->f_8)(GT_LOAD_P(GenObj_2c_retry_002fd680_obj1, frame.f_20[0]), value);
}
