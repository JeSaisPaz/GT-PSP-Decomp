/* GT PSP EBOOT 0x000846f0 - leaf helper */
#include "gen_sg2_b4.h"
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

void gen_sg2_b4_000846f0(GenObj_sg2_b4_arg0_7e6513 *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  s32 offset;
  GenObj_sg2_b4_000846f0_ptr *entry;
  if (((void *) GT_LOAD_P(void, object->f_0)) == 0)
  {
    entry = GT_LOAD_P(GenObj_sg2_b4_000846f0_ptr, object->f_4);
  }
  else
  {
    GT_LOAD_FN(GenVfn_000846f0_1, GT_LOAD_P(GenVt_000846f0_obj1, ((GenObj_sg2_b4_000846f0_obj1 *) ((void *) GT_LOAD_P(void, object->f_0)))->f_0)->f_8)(((GenObj_sg2_b4_000846f0_obj1 *) ((void *) GT_LOAD_P(void, object->f_0))), gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
    entry = GT_LOAD_P(GenObj_sg2_b4_000846f0_ptr, object->f_4);
  }
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_000846f0_2, GT_LOAD_P(GenVt_000846f0_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_000846f0_2, GT_LOAD_P(GenVt_000846f0_ptr, entry->f_0)->f_c)(entry);
      return;
    }
  }
  return;
}
