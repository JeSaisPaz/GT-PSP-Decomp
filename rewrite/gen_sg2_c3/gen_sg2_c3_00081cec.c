/* GT PSP EBOOT 0x00081cec - leaf helper */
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

void gen_sg2_c3_00081cec(GenObj_sg2_c3_arg0_5ffe40 *value)
{
  GenFrame_00081cec frame;
  s32 state;
  GenObj_sg2_c3_00081cec_ptr *entry;
  u8 *cursor;
  u32 *handle;
  if (GT_LOAD_P(void, value->f_190_ptr) == 0)
  {
    entry = (void *) GT_LOAD_P(void, value->f_194_ptr);
  }
  else
  {
    GT_LOAD_FN(GenVfn_00081cec_1, GT_LOAD_P(GenVt_00081cec_obj1, ((GenObj_sg2_c3_00081cec_obj1 *) GT_LOAD_P(void, value->f_190_ptr))->f_0)->f_2c)(((GenObj_sg2_c3_00081cec_obj1 *) GT_LOAD_P(void, value->f_190_ptr)));
    value->f_190 = 0;
    entry = (void *) GT_LOAD_P(void, value->f_194_ptr);
  }
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_00081cec_1, GT_LOAD_P(GenVt_00081cec_ptr, entry->f_0)->f_2c)(entry);
    value->f_194 = 0;
  }
  gen_callee_d68c02_00080b98(value);
  handle = (void *) (((u8 *) GT_LOAD_P(void, value->f_188)) + (-0xc));
  if (handle == gen_arru32_00571298)
  {
    cursor = (void *) GT_LOAD_P(void, value->f_184_ptr);
  }
  else
  {
    if (gt_xadd_0035c804((void *) (((u8 *) GT_LOAD_P(void, value->f_188)) + (-4)), 0xffffffff) < 1)
    {
      gen_callee_42d816_0038f554(handle, frame.f_1f);
      cursor = (void *) GT_LOAD_P(void, value->f_184_ptr);
    }
    else
    {
      cursor = (void *) GT_LOAD_P(void, value->f_184_ptr);
    }
  }
  if ((cursor + (-0xc)) == gen_arru8_00571298)
  {
    entry = GT_LOAD_P(GenObj_sg2_c3_00081cec_ptr, value->f_6c);
  }
  else
  {
    state = gen_callee_fd4175_0035c804(cursor + (-4), 0xffffffff);
    if (state < 1)
    {
      gen_callee_42d816_0038f554(cursor + (-0xc), &frame.f_20);
      entry = GT_LOAD_P(GenObj_sg2_c3_00081cec_ptr, value->f_6c);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_sg2_c3_00081cec_ptr, value->f_6c);
    }
  }
  if ((entry != 0) && ((cursor = GT_LOAD_P(void, entry->f_4_ptr1), GT_STORE_P(entry->f_4 , cursor + (-1)), cursor == ((void *) 1))))
  {
    GT_LOAD_FN(GenVfn_00081cec_2, GT_LOAD_P(GenVt_00081cec_ptr, entry->f_0)->f_8)(entry);
    cursor = GT_LOAD_P(void, entry->f_8_ptr1);
    GT_STORE_P(entry->f_8 , cursor + (-1));
    if (cursor == ((void *) 1))
    {
      GT_LOAD_FN(GenVfn_00081cec_2, GT_LOAD_P(GenVt_00081cec_ptr, entry->f_0)->f_c)(entry);
    }
  }
  GT_STORE_P(value->f_50 , gen_tbl_004bd798);
  gen_callee_0f60a1_002f46dc(&value->f_50_ptr1);
  return;
}
