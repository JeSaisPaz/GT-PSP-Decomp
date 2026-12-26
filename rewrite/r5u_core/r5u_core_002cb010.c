/* GT PSP EBOOT 0x002cb010 - step the audio channel state */
#include "r5u_core.h"

void r5u_core_002cb010(R5uObj_002cb010_value *value)
{
  R5uObj_002cb010_ptr *entry;
  u8 *frame;
  s32 index;
  r5u_data_004fc44c = 1 - r5u_data_004fc44c;
  r5u_callee_0035508c(r5u_arru32_004fc440[(s32) r5u_data_004fc44c], r5u_data_004fc448);
  r5u_callee_00354f84();
  if (value->f_522 == '\0')
  {
    frame = (((u8 *) value) + 0xfc) + (value->f_f8 * 0xd4);
  }
  else
  {
    frame = ((((u8 *) value) + 0xfc) + (value->f_f8 * 0xd4)) + 0x1a8;
  }
  r5u_callee_002f69f8(frame);
  r5u_callee_002f6a10(((u8 *) value) + 0x44c);
  entry = r5u_callee_002f6a04();
  GT_LOAD_FN(R5uVfn_002cb010_1, GT_LOAD_P(R5uVt_002cb010_ptr, entry->f_0)->f_18)(entry);
  index = 0;
  if ((value->f_18 < 2) && (gt_fpu_mul(gt_fpu_cvt_s_w(value->f_f0), 1e-06f) < 0.017166667f))
  {
    index = value->f_f8;
  }
  r5u_callee_003531f4(r5u_arru8_004dba88 + (index * 0x40));
  r5u_callee_00354874(0x6d);
  return;
}

