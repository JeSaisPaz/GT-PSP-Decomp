/* GT PSP EBOOT 0x0008a62c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008a62c(float fvalue, GenObj_front_08_arg1_99db51 *object2, u32 value3)
{
  GenFrame_0008a62c frame;
  u32 *handle;
  GenObj_front_08_0008a62c_tmp *entry;
  GenObj_front_08_0008a62c_ptr2 *entry2;
  s8 *handle2;
  float fvalue2;
  handle = gen_callee_383d7c_0009017c(GT_LOAD_P(s32, object2->f_c));
  handle2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_front_08_0008a62c_tmp, object2->f_4)->f_618_ptr1);
  if ((((((*handle) & 0x40) != 0) || (((*handle) & 4) != 0)) && ((entry = gen_callee_98e7f1_000d6788(GT_LOAD_P(GenObj_front_08_0008a62c_tmp, object2->f_4), value3), entry->f_25 == '\0'))) && (((((u8) entry->f_27) == '\0') && (((u8) entry->f_26) == '\0')) && (((*handle2) != '\0') && ((entry = gen_callee_fd4856_000d72c8(GT_LOAD_P(GenObj_front_08_0008a62c_tmp, object2->f_4), value3), entry != 0)))))
  {
    entry2 = gen_callee_42ab6c_000d8d28(GT_LOAD_P(GenObj_front_08_0008a62c_tmp, object2->f_4), value3);
    fvalue2 = (float) GT_LOAD_FN(GenVfn_0008a62c_1, GT_LOAD_P(GenVt_0008a62c_ptr2, entry2->f_0)->f_10)(entry2);
    if (((*handle) & 4) == 0)
    {
      entry = GT_LOAD_P(GenObj_front_08_0008a62c_tmp, object2->f_4);
    }
    else
    {
      if (GenDivF(fvalue, fvalue2) < 5.0f)
      {
        return;
      }
      entry = GT_LOAD_P(GenObj_front_08_0008a62c_tmp, object2->f_4);
    }
    frame.f_40[0] = (u16) value3;
    (*(u8 *) (void *) &GT_LOAD_P(GenObj_front_08_GenObjNest_0008a62c_2, entry->f_618)->f_0) = 0;
    GT_LOAD_FN(GenVfn_0008a62c_2, GT_LOAD_P(GenVt_0008a62c_object2, object2->f_0)->f_70)(object2, ((void *) GT_LOAD_P(GenObj_front_08_0008a62c_tmp, object2->f_4)) + 4, frame.f_40, 1, 0, 0);
  }
  return;
}
