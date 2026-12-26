/* GT PSP EBOOT 0x0009dd84 - leaf helper */
#include "gen_sg2_chunk5.h"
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

void gen_sg2_chunk5_0009dd84(GenObj_sg2_chunk5_arg0_20b06d *value, s32 value2, void *value3, u32 value4, u32 value5_word, u32 value6, GenObj_sg2_chunk5_arg6_6c1531 *object7, u32 value8)
{
  u8 value5 = (u8) value5_word;
  GenObj_sg2_chunk5_0009dd84_tmp *handle;
  s32 state;
  u32 result;
  s32 word;
  u32 result2;
  GenObj_sg2_chunk5_0009dd84_ptr *entry;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  GenObj_sg2_chunk5_0009dd84_tmp *entry2;
  value6 = value6 & 0xff;
  word = (s32) (*((s16 *) (((u8 *) GT_LOAD_P(void, value->f_10)) + (value2 * 2))));
  entry = (void *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk5_0009dd84_ptr, value->f_8)) + (word * 0x430));
  handle = (void *) GT_LOAD_FN(GenVfn_0009dd84_2, GT_LOAD_P(GenVt_0009dd84_ptr, entry->f_0)->f_7c)(entry);
  if (handle == 0)
  {
    return;
  }
  handle = GT_LOAD_P(GenObj_sg2_chunk5_0009dd84_tmp, value->f_4c);
  if (value5 == '\0')
  {
    result = 0;
    result2 = 0;
    if (object7 == 0)
      goto label_1;
    state = GT_LOAD_FN(GenVfn_0009dd84_4, GT_LOAD_P(GenVt_0009dd84_object7, object7->f_0)->f_60)(object7, 0, 0, 0, 0, 0);
    if (state != 0)
    {
      result2 = 2;
    }
  }
  else
  {
    result = 0;
    result2 = 4;
    if (object7 == 0)
      goto label_1;
  }
  result = gen_callee_435d88_000930d4(((void *) object7) + 0x20);
  label_1:
  gen_callee_7b3c12_001492e0(value->f_54, value2, result2, value6, ((void *) handle) + (word * 0x690), result, gt_ptr_from_u32(*((u32 *) (((u8 *) GT_LOAD_P(void, value->f_20)) + (value2 * 4)))));

  gen_callee_fad5a3_00149484(value->f_54, value2, value3, value4, 0);
  result = gen_callee_53b526_00148ff8(value->f_54, value2);
  result2 = value->f_50;
  fvalue = gen_callee_59d5c0_0015123c(result);
  fvalue2 = gen_callee_39d42f_00151248(result);
  fvalue3 = gen_callee_cdb4af_00151254(result);
  fvalue4 = gen_callee_7660d1_00151260(result);
  fvalue5 = gen_callee_95585f_0015126c(result);
  gen_callee_f0777d_000ab2c8(fvalue, fvalue2, fvalue3, 0.20000000298023224f, fvalue4, fvalue5, result2, value2);
  GT_LOAD_FN(GenVfn_0009dd84_1, GT_LOAD_P(GenVt_0009dd84_obj1, ((GenObj_sg2_chunk5_0009dd84_obj1 *) GT_LOAD_P(void, value->f_50_ptr))->f_0)->f_10)(GT_LOAD_P(void, value->f_50_ptr), value2);
  GT_LOAD_FN(GenVfn_0009dd84_3, GT_LOAD_P(GenVt_0009dd84_ptr, entry->f_0)->f_dc)(entry, value3, value4);
  GT_LOAD_FN(GenVfn_0009dd84_1, GT_LOAD_P(GenVt_0009dd84_ptr, entry->f_0)->f_30)(entry, 0);
  entry2 = gen_callee_c8a27d_000ab28c(value->f_50, value2);
  GT_STORE_P(entry->f_1e4_ptr1 , entry2);
  entry2->f_3fc = result;
  entry2->f_3f8_u32 = value6;
  if (value6 == 1)
  {
    entry2->f_3f8 = value2;
  }
  gen_callee_fa636e_001495a0(value->f_54, value2);
  gen_callee_fc058f_000ab2e0(value->f_50, value2);
  gen_callee_312e11_0009f86c(entry, value8, value2);
  gen_callee_899023_0009f980(entry, value2, ((void *) value) + 4);
  gen_callee_a4ce40_0009f718(entry);
  return;
}
