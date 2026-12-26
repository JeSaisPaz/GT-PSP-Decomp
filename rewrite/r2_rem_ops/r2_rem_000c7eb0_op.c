/* GT PSP EBOOT 0x000c7eb0 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000c7eb0_op(GenObj_rem_arg0_7f4490 *value)
{
  s32 offset;
  float fvalue;
  float fvalue2;
  fvalue = (float) GT_LOAD_FN(GenVfn_000c7eb0_1, GT_LOAD_P(GenVt_000c7eb0_obj1, ((GenObj_rem_000c7eb0_obj1 *) GT_LOAD_P(void, value->f_63c))->f_0)->f_14)(((GenObj_rem_000c7eb0_obj1 *) GT_LOAD_P(void, value->f_63c)));
  fvalue2 = value->f_5e0;
  if (fvalue <= fvalue2)
  {
    fvalue2 = GenSubF(fvalue2, fvalue);
    value->f_5e0 = fvalue2;
  }
  if (fvalue2 < 0.0f)
  {
    value->f_5e0 = GenAddF(fvalue, fvalue2);
    fvalue2 = value->f_5e4;
  }
  else
  {
    fvalue2 = value->f_5e4;
  }
  if (fvalue <= fvalue2)
  {
    fvalue2 = GenSubF(fvalue2, fvalue);
    value->f_5e4 = fvalue2;
  }
  if (fvalue2 < 0.0f)
  {
    value->f_5e4 = GenAddF(fvalue, fvalue2);
    fvalue2 = value->f_5e8;
  }
  else
  {
    fvalue2 = value->f_5e8;
  }
  if (fvalue <= fvalue2)
  {
    fvalue2 = GenSubF(fvalue2, fvalue);
    value->f_5e8 = fvalue2;
  }
  if (fvalue2 < 0.0f)
  {
    value->f_5e8 = GenAddF(fvalue, fvalue2);
    offset = value->f_5d8;
  }
  else
  {
    offset = value->f_5d8;
  }
  if (0x23 < offset)
  {
    offset = offset + (-0x24);
    value->f_5d8 = offset;
  }
  if (offset < 0)
  {
    value->f_5d8 = offset + 0x24;
    offset = value->f_5dc;
  }
  else
  {
    offset = value->f_5dc;
  }
  if (0x23 < offset)
  {
    offset = offset + (-0x24);
    value->f_5dc = offset;
  }
  if (offset < 0)
  {
    value->f_5dc = offset + 0x24;
  }
  return;
}
