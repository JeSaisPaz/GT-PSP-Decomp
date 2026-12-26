/* GT PSP EBOOT 0x000880e4 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_shikiri_us01_000880e4(GenObj_front_08_arg0_f34b46 *object, u32 value2, u32 value3)
{
  GenFrame_000880e4 frame;
  u32 *handle;
  GenObj_front_08_000880e4_tmp *entry;
  void *handle2;
  s8 *handle3;
  handle = gen_callee_383d7c_0009017c(GT_LOAD_P(s32, object->f_c));
  handle3 = GT_LOAD_P(void, GT_LOAD_P(GenObj_front_08_000880e4_tmp, object->f_4)->f_618_ptr1);
  if ((((((*handle) & 0x20) != 0) && ((entry = gen_callee_98e7f1_000d6788(GT_LOAD_P(GenObj_front_08_000880e4_tmp, object->f_4), value2), entry->f_25 == '\0'))) && (entry->f_27 == '\0')) && (((((u8) entry->f_26) == '\0') && ((*handle3) != '\0')) && ((entry = gen_callee_fd4856_000d72c8(GT_LOAD_P(GenObj_front_08_000880e4_tmp, object->f_4), value2), entry != 0))))
  {
    entry = gen_callee_39f7e8_000dcbe4(GT_LOAD_P(GenObj_front_08_000880e4_tmp, object->f_4), value3);
    handle2 = gen_callee_93b2f9_000d6f90(GT_LOAD_P(GenObj_front_08_000880e4_tmp, object->f_4), gen_str_0049c770);
    if (entry == handle2)
    {
      entry = GT_LOAD_P(GenObj_front_08_000880e4_tmp, object->f_4);
    }
    else
    {
      handle2 = gen_callee_93b2f9_000d6f90(GT_LOAD_P(GenObj_front_08_000880e4_tmp, object->f_4), gen_str_0049c778);
      if (entry == handle2)
      {
        entry = GT_LOAD_P(GenObj_front_08_000880e4_tmp, object->f_4);
      }
      else
      {
        handle2 = gen_callee_93b2f9_000d6f90(GT_LOAD_P(GenObj_front_08_000880e4_tmp, object->f_4), gen_str_0049c780);
        if (entry != handle2)
        {
          return;
        }
        entry = GT_LOAD_P(GenObj_front_08_000880e4_tmp, object->f_4);
      }
    }
    frame.f_30[0] = (u16) value2;
    (*(u8 *) (void *) &GT_LOAD_P(GenObj_front_08_GenObjNest_000880e4_2, entry->f_618)->f_0) = 0;
    GT_LOAD_FN(GenVfn_000880e4_1, GT_LOAD_P(GenVt_000880e4_object, object->f_0)->f_70)(object, ((void *) GT_LOAD_P(GenObj_front_08_000880e4_tmp, object->f_4)) + 4, frame.f_30, 1, 0, 0);
  }
  return;
}
