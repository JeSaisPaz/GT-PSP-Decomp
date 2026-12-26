/* GT PSP EBOOT 0x0009dbc8 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009dbc8(GenObj_front_08_arg0_4e8c1d *value, s32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8)
{
  GenObj_front_08_0009dbc8_ptr *entry;
  s32 offset;
  entry = GT_LOAD_P(GenObj_front_08_0009dbc8_ptr, value->f_50);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_0009dbc8_1, GT_LOAD_P(GenVt_0009dbc8_ptr, entry->f_0)->f_14)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8);
  }
  offset = (s32) (*((s16 *) (((void *) GT_LOAD_P(void, value->f_10)) + (value2 * 2))));
  if (((-1) < offset) && ((*((s8 *) (((void *) GT_LOAD_P(void, value->f_c)) + offset))) != '\0'))
  {
    entry = ((void *) GT_LOAD_P(GenObj_front_08_0009dbc8_ptr, value->f_8)) + (offset * 0x430);
    offset = GT_LOAD_FN(GenVfn_0009dbc8_2, GT_LOAD_P(GenVt_0009dbc8_ptr, entry->f_0)->f_7c)(entry);
    if (offset != 0)
    {
      gen_callee_bf03c9_001495f0(value->f_54, value2);
      GT_LOAD_FN(GenVfn_0009dbc8_3, GT_LOAD_P(GenVt_0009dbc8_ptr, entry->f_0)->f_e0)(entry, 0);
      entry->f_1e0 = 0;
      entry->f_1e4 = 0;
      gen_callee_d6b33d_0014963c(value->f_54, value2);
      return;
    }
  }
  return;
}
