/* GT PSP EBOOT 0x000cbcd4 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000cbcd4_op(GenObj_t12_arg0_b6ab65 *context)
{
  GenObj_t12_000cbcd4_fval *record;
  s32 code;
  u32 query;
  float limit;
  record = r2_fn_a_000d6788(context->f_0, context->f_10);
  if (record->f_14 != record->f_18)
  {
    return 0;
  }
  if (record->f_0 < record->f_c)
  {
    return 0;
  }
  code = r2_fn_000fa2fc(GT_LOAD_P(s32, context->f_c));
  if (code != 0)
  {
    if (context->f_95 != '\0')
    {
      if ((s32) gt_fpu_bits(record->f_18) < 2)
      {
        return 0;
      }
      query = r2_fn_000fa518(GT_LOAD_P(s32, context->f_c));
      code = r2_fn_a_000f7144(0.0f, record->f_4, record->f_0, query);
      if (code < 1)
      {
        return 0;
      }
      return 1;
    }
    query = r2_fn_000fa518(GT_LOAD_P(s32, context->f_c));
    limit = r2_fn_000f9c18(code);
    code = r2_fn_000f7144(limit, record->f_4, record->f_0, query);
    if (0 < code)
    {
      return 1;
    }
  }
  return 0;
}
