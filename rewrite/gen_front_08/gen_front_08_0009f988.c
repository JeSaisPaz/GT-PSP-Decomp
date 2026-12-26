/* GT PSP EBOOT 0x0009f988 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009f988(GenObj_front_08_arg0_5a52ef *object)
{
  s32 state;
  GenObj_front_08_0009f988_ptr *entry;
  s32 offset;
  GenObj_front_08_0009f988_ptr2 *entry2;
  s32 *handle;
  handle = ((void *) object) + 0x20;
  gen_callee_4b6fa3_000a6230(GenBitsF32((u32) 0x3c888889), handle);
  object->f_38 = object->f_269;
  state = gen_callee_7a0390_0009f844(object);
  if (state == 0)
  {
    gen_callee_2021ae_000a41a0(((void *) object) + 0x318, handle);
    state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0009f988_object, object->f_0);
  }
  else
  {
    state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0009f988_object, object->f_0);
  }
  GT_LOAD_FN(GenVfn_0009f988_1, GT_LOAD_P(GenVt_0009f988_object, object->f_0)->f_30)(object, 0);
  if (GT_LOAD_P(GenObj_front_08_GenObjNest_0009f988_1, object->f_1e4) != 0)
  {
    GT_LOAD_P(GenObj_front_08_GenObjNest_0009f988_1, object->f_1e4)->f_43e = (s8) object->f_2f8;
  }
  state = gen_callee_7a0390_0009f844(object);
  if (state == 0)
  {
    state = object->f_310;
    offset = 0;
    entry2 = (void *) object;
    if (0 < state)
    {
      do
      {
        entry = GT_LOAD_P(GenObj_front_08_0009f988_ptr, entry2->f_300);
        offset = offset + 1;
        if (entry != 0)
        {
          GT_LOAD_FN(GenVfn_0009f988_2, GT_LOAD_P(GenVt_0009f988_ptr, entry->f_0)->f_8)(entry, object->f_18, object, handle, ((void *) object) + 0x270);
          state = object->f_310;
        }
        entry2 = ((void *) entry2) + 4;
      }
      while (offset < state);
    }
  }
  return;
}
