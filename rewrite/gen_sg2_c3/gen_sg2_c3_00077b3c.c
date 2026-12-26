/* GT PSP EBOOT 0x00077b3c - leaf helper */
#include "gen_sg2_c3.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void gen_sg2_c3_00077b3c(GenObj_sg2_c3_arg0_519d3d *object)
{
  GenObj_sg2_c3_00077b3c_ptr *entry;
  void *handle;
  s32 offset;
  s32 cnt;
  if ((object->f_24 << 1) < 0)
  {
    cnt = object->f_c;
    label_1:
    if (cnt < 1)
    {
      handle = GT_LOAD_P(void, object->f_4);
      goto label_2;
    }

    if (GT_LOAD_P(GenObj_sg2_c3_GenObjNest_00077b3c_1, object->f_0) != 0)
    {
      handle = GT_LOAD_P(void, object->f_4);
      goto label_2;
    }
    entry = gen_callee_0c0786_0035e344(100);
    gen_callee_10ee9c_0009f1b4(entry, object->f_c);
    GT_STORE_P(object->f_0 , (GenObj_sg2_c3_GenObjNest_00077b3c_1 *) (void *) entry);
    GT_LOAD_FN(GenVfn_00077b3c_3, GT_LOAD_P(GenVt_00077b3c_ptr, entry->f_0)->f_8)(entry);
    GT_LOAD_FN(GenVfn_00077b3c_1, GT_LOAD_P(GenVt_00077b3c_obj1, ((GenObj_sg2_c3_00077b3c_obj1 *) ((void *) GT_LOAD_P(GenObj_sg2_c3_GenObjNest_00077b3c_1, object->f_0)))->f_0)->f_68)((void *) GT_LOAD_P(GenObj_sg2_c3_GenObjNest_00077b3c_1, object->f_0), 0, 0);
  }
  else
  {
    object->f_10 = object->f_1c;
    object->f_14 = object->f_20;
    object->f_c = object->f_18;
    if (0 < object->f_18)
    {
      offset = 0;
      entry = ((void *) object) + 0x2c;
      do
      {
        offset = offset + 1;
        gen_callee_a6b043_00077980(entry, object->f_10, object->f_14);
        cnt = object->f_c;
        entry = ((void *) entry) + 0x38;
      }
      while (offset < cnt);
      object->f_24 = object->f_24 | 0x40000000;
      goto label_1;
    }
  }
  handle = GT_LOAD_P(void, object->f_4);
  label_2:
  if (handle == 0)
  {
    handle = gen_callee_0c0786_0035e344(0x44);
    gen_callee_cba2d8_000942c4(handle);
    GT_STORE_P(object->f_4_ptr1 , handle);
    gen_callee_59dc4d_00094664(handle, GT_LOAD_P(GenObj_sg2_c3_GenObjNest_00077b3c_1, object->f_0)->f_54);
    GT_LOAD_FN(GenVfn_00077b3c_2, GT_LOAD_P(GenVt_00077b3c_obj2, ((GenObj_sg2_c3_00077b3c_obj2 *) ((void *) GT_LOAD_P(void, object->f_4)))->f_0)->f_14)((void *) GT_LOAD_P(void, object->f_4), 0, 0, 0);
    return;
  }

  return;
}
