/* GT PSP EBOOT 0x002df708 - leaf helper */
#include "p2_b11_00.h"
u32 fn_sgxseq_002df708(Arg0Object_00c41f *value)
{
  s8 offset;
  s32 delta;
  LocalView_p2_b11_00_002df708_tmp2 *object_ptr;
  delta = value->s32_6c;
  if (delta < 0)
  {
    if ((gen_data_004dbb3c & 1) != 0)
    {
      fn_str_s_s_d_s_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048d45c, 0x275, gen_str_0048d508);
    }
  }
  else
  {
    if (value->s8_5a == '\0')
    {
      object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b11_00_002df708_tmp2, value->ptr_10)->voidptr_10);
      if ((-1) < object_ptr->s16_ea)
      {
        delta = fn_str_getsyncsignalcount_002ddd20(*((s16 *) (((u8 *) gt_ptr_from_u32(*((u32 *) (((u8 *) gt_ptr_from_u32(*((u32 *) (((u8 *) value) + 0x10)))) + 0x10)))) + 0xea)));
        if (delta <= object_ptr->s32_ec)
        {
          return 0;
        }
        value->s32_4c = value->s32_4c - gt_fpu_trunc_w(GenMulF(object_ptr->f32_f0, gen_fdata_004b2124));
        GT_LOAD_P(LocalView_p2_b11_00_002df708_tmp2, value->ptr_10)->u32_c = GT_LOAD_P(LocalView_p2_b11_00_002df708_tmp2, value->ptr_10)->u32_c | 0x100;
        delta = value->s32_6c;
      }
      offset = *((s8 *) (((u8 *) (((void *) value) + delta)) + 0x70));
      if ((offset < '\0') || ((*((s8 *) (((u8 *) (((void *) value) + delta)) + 0x70)) = offset + (-1), '\0' < offset)))
      {
        value->u32_48 = *((u32 *) (((u8 *) (((void *) value) + (delta * 4))) + 0x74));
        return 1;
      }
    }
    value->s32_6c = delta + (-1);
  }
  return 1;
}
