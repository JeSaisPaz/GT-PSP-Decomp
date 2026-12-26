/* GT PSP EBOOT 0x00094918 - leaf helper */
#include "gen_sg2_c5.h"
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

void gen_sg2_c5_00094918(GenObj_sg2_c5_arg0_e10b6d *value, u32 value2, GenObj_sg2_c5_arg2_e10c6e *object3, u32 value4)
{
  GenFrame_00094918 frame;
  void *cursor;
  void *handle;
  GenObj_sg2_c5_00094918_ptr *entry;
  u32 *handle2;
  void *handle3;
  void *handle4;
  if (value->f_3c != 0)
  {
    if (GT_LOAD_P(GenObj_sg2_c5_GenObjNest_00094918_1, value->f_38) == 0)
    {
      cursor = (void *) GT_LOAD_P(void, value->f_40_ptr);
      goto label_1;
    }
    GT_LOAD_P(GenObj_sg2_c5_GenObjNest_00094918_1, value->f_38)->f_10 = value2;
    handle = gen_callee_9e87df_000c7fd4();
    gen_callee_64717b_000c744c(handle, GT_LOAD_P(GenObj_sg2_c5_GenObjNest_00094918_1, value->f_38));
    handle = gen_callee_f2c458_000c6548();
    gen_callee_3dabeb_000c57c4(handle, GT_LOAD_P(GenObj_sg2_c5_GenObjNest_00094918_1, value->f_38));
    frame.f_40 = 0;
    GT_STORE_P(frame.f_3c , 0);
    GT_STORE_P(frame.f_38 , 0);
    frame.f_34 = 0;
    frame.f_30 = 0;
    gen_callee_384c5c_000c0d5c(GT_LOAD_P(GenObj_sg2_c5_GenObjNest_00094918_1, value->f_38), &frame.f_40);
    if (object3 == 0)
    {
      entry = (void *) GT_LOAD_P(void, value->f_3c_ptr);
    }
    else
      if (GT_LOAD_P(GenObj_sg2_c5_GenObjNest_00094918_2, object3->f_0) == 0)
    {
      entry = (void *) GT_LOAD_P(void, value->f_3c_ptr);
    }
    else
    {
      GT_STORE_P(frame.f_3c , GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c5_GenObjNest_00094918_2, object3->f_0)->f_4_ptr));
      entry = (void *) GT_LOAD_P(void, value->f_3c_ptr);
    }
    GT_LOAD_FN(GenVfn_00094918_1, GT_LOAD_P(GenVt_00094918_ptr, entry->f_0)->f_c)(entry, &frame.f_40);
  }
  cursor = (void *) GT_LOAD_P(void, value->f_40_ptr);
  label_1:
  if (cursor != 0)
  {
    cursor = gen_callee_8156aa_000ad330();
    if (cursor != 0)
    {
      entry = gen_callee_8156aa_000ad330();
      cursor = (GenObj_sg2_c5_GenObjNest_00094918_1 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c5_GenObjNest_00094918_1, value->f_38)) + 8);
      if (GT_LOAD_P(GenObj_sg2_c5_GenObjNest_00094918_1, value->f_38) == 0)
      {
        cursor = 0;
      }
      GT_LOAD_FN(GenVfn_00094918_1, GT_LOAD_P(GenVt_00094918_ptr, entry->f_0)->f_10)(entry, cursor);
    }
    frame.f_30 = 1;
    handle2 = frame.f_2c;
    frame.f_2c[0] = 0;
    while (handle2 = (u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle2) + 4), frame.f_1c != handle2)
    {
      *handle2 = 0;
    }

    cursor = GT_LOAD_P(GenObj_sg2_c5_GenObjNest_00094918_1, value->f_38);
    frame.f_40 = value->f_3c_u32;
    GT_STORE_P(frame.f_3c , cursor + 8);
    GT_STORE_P(frame.f_38 , cursor + 0xc);
    if (cursor == 0)
    {
      GT_STORE_P(frame.f_38 , 0);
      GT_STORE_P(frame.f_3c , 0);
    }
    if (object3 != 0)
    {
      handle4 = GT_LOAD_P(GenObj_sg2_c5_GenObjNest_00094918_2, object3->f_0);
      cursor = 0;
      if (handle4 != 0)
      {
        do
        {
          handle3 = cursor + 4;
          *((u32 *) (((s32)(__INTPTR_TYPE__) frame.f_2c) + cursor)) = *((u32 *)(__INTPTR_TYPE__) ((((u32)(__INTPTR_TYPE__) handle4) + ((u32)(__INTPTR_TYPE__) cursor)) + 8));
          cursor = handle3;
        }
        while (handle3 != ((void *) 0x10));
      }
    }
    frame.f_34 = value4;
    GT_LOAD_FN(GenVfn_00094918_1, GT_LOAD_P(GenVt_00094918_obj1, ((GenObj_sg2_c5_00094918_obj1 *) GT_LOAD_P(void, value->f_40_ptr))->f_0)->f_8)(GT_LOAD_P(void, value->f_40_ptr), &frame.f_40);
  }

  return;
}
