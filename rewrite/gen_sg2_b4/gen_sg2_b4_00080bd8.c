/* GT PSP EBOOT 0x00080bd8 - leaf helper */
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

void gen_sg2_b4_00080bd8(GenObj_sg2_b4_arg0_eaf3fc *value, u32 value2)
{
  GenObj_sg2_b4_00080bd8_ptr *entry;
  GenObj_sg2_b4_00080bd8_tmp *entry2;
  float fvalue;
  entry2 = GT_LOAD_P(GenObj_sg2_b4_00080bd8_tmp, value->f_44);
  if (entry2 == 0)
  {
    return;
  }
  entry = GT_LOAD_P(GenObj_sg2_b4_00080bd8_ptr, value->f_48);
  if (entry != 0)
  {
    entry2 = (void *) GT_LOAD_FN(GenVfn_00080bd8_2, GT_LOAD_P(GenVt_00080bd8_ptr, entry->f_0)->f_14)(entry, gt_ptr_from_u32(value2));
    if (entry2 != 0)
    {
      fvalue = GT_LOAD_FN(GenVfn_00080bd8_1, GT_LOAD_P(GenVt_00080bd8_obj1, ((GenObj_sg2_b4_00080bd8_obj1 *) GT_LOAD_P(GenObj_sg2_b4_00080bd8_ptr, value->f_48))->f_0)->f_50)(GT_LOAD_P(GenObj_sg2_b4_00080bd8_ptr, value->f_48), value2);
      entry2 = GT_LOAD_P(GenObj_sg2_b4_00080bd8_tmp, value->f_44);
      goto label_1;
    }
    entry2 = GT_LOAD_P(GenObj_sg2_b4_00080bd8_tmp, value->f_44);
  }
  fvalue = value->f_164;
  label_1:
  if ((value->f_78 << 0x11) < 0)
  {
    fvalue = GenBitsF32((u32) gt_fpu_bits(gen_callee_37ba4f_0036328c(fvalue, GenBitsF32((u32) 0x3f800000))));
  }

  entry2->f_1c = fvalue;
  return;
}
