/* GT PSP EBOOT 0x000e7964 - leaf helper */
#include "r2_rem_ops.h"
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

u32 r2_rem_000e7964_op(GenObj_rem_arg0_bfaa63 *value, u32 value2, u32 value3)
{
  GenObj_rem_000e7964_tmp *entry;
  u32 word;
  s32 offset;
  entry = (void *) GT_LOAD_FN(GenVfn_000e7964_1, GT_LOAD_P(GenVt_000e7964_obj1, ((GenObj_rem_000e7964_obj1 *) GT_LOAD_P(GenObj_rem_000e7964_tmp, value->f_538))->f_0)->f_9c)(((GenObj_rem_000e7964_obj1 *) GT_LOAD_P(GenObj_rem_000e7964_tmp, value->f_538)), gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
  if (entry == 0)
  {
    gen_callee_7811b5_00306998(0x25);
    word = 0;
  }
  else
  {
    value->f_588 = 0;
    offset = 0;
    entry = (void *) value;
    do
    {
      offset = offset + 1;
      entry->f_598 = 0xffffffff;
      entry->f_5a8 = 0;
      entry = ((void *) entry) + 4;
    }
    while (offset != 4);
    gen_data_004d9580 = gt_u32_from_ptr((const void *)gen_func_000e861c);
    gen_data_004d9400 = gt_u32_from_ptr((const void *)gen_func_000e7cbc);
    gen_data_004d93c8 = gt_u32_from_ptr((const void *)gen_func_000e83c4);
    gen_data_004d93e0 = gt_u32_from_ptr((const void *)gen_func_000e7cfc);
    gen_data_004d957c = gt_u32_from_ptr((const void *)gen_func_000e856c);
    gen_data_004d93c4 = gt_u32_from_ptr((const void *)gen_func_000e8328);
    gen_callee_5e6884_00304544(GT_LOAD_P(GenObj_rem_000e7964_tmp, value->f_538), gen_code_000e71f8, value);
    gen_callee_052682_0030459c(GT_LOAD_P(GenObj_rem_000e7964_tmp, value->f_538), gen_code_000e7208, value);
    value->f_570 = 0;
    value->f_574 = 0;
    gen_callee_8d52c8_003045f4(GT_LOAD_P(GenObj_rem_000e7964_tmp, value->f_538), gen_code_000e7954, value);
    GT_LOAD_FN(GenVfn_000e7964_2, GT_LOAD_P(GenVt_000e7964_obj1, ((GenObj_rem_000e7964_obj1 *) GT_LOAD_P(GenObj_rem_000e7964_tmp, value->f_538))->f_0)->f_f8)(GT_LOAD_P(GenObj_rem_000e7964_tmp, value->f_538), gt_u32_from_ptr((const void *)gen_func_000e828c), value);
    value->f_5b8 = 0;
    value->f_5b9 = 0;
    gen_callee_962ed5_003047c0(GT_LOAD_P(GenObj_rem_000e7964_tmp, value->f_538), gen_code_000ea14c, value);
    gen_callee_181642_003046a4(GT_LOAD_P(GenObj_rem_000e7964_tmp, value->f_538), gt_u32_from_ptr((const void *)gen_func_000e9758), value);
    word = 1;
  }
  return word;
}
