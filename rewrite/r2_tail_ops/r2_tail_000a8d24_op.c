/* GT PSP EBOOT 0x000a8d24 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000a8d24_op(GenObj_tailfin_arg0_d3ce56 *arg)
{
  GenFrame_000a8d24 frame;
  u32 slot;
  GenObj_tailfin_000a8d24_tmp2 *item;
  void *ref;
  GenObj_tailfin_000a8d24_tmp4 *item_b;
  s32 index_a;
  u32 index;
  void *ref_b;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  index_a = 0;
  item_b = (((void *)( arg))) + 0x60;
  do
  {
    if ((item_b->f_24 & 2) != 0)
    {
      index = item_b->f_44;
      ref_b = GT_LOAD_P(void, item_b->f_40);
      frame.f_68 = item_b->f_14;
      frame.f_64 = item_b->f_18;
      ref = (((void *)(((u8 *)(ref_b)) + ((index * 0x44)) + (0x74))));
      fvalue3 = 1.0f;
      fvalue4 = 0.0f;
      r2_fn_a_00346c30(&frame.f_68, &frame.f_68, ref);
      item = (((GenObj_tailfin_000a8d24_tmp2 *)(void *)(((u8 *)(ref_b)) + (((((index + 1u) & 7) * 0x44))) + (0x70))));
      frame.f_60 = item->f_4;
      frame.f_5c = item->f_8;
      r2_fn_a_00346c30(&frame.f_60, &frame.f_60, ref);
      fvalue = (float) r2_fn_00346bcc(&frame.f_60, &frame.f_60);
      fvalue = GenDivF(fvalue3, fvalue);
      fvalue2 = (float) r2_fn_00346bcc(&frame.f_68, &frame.f_60);
      fvalue2 = GenMulF(fvalue, fvalue2);
      if (!((fvalue2) < (fvalue4)))
      {
        if (!((fvalue3) < (fvalue2)))
        {
          fvalue3 = (float) r2_fn_00346bec(&frame.f_68, &frame.f_60);
          if (fvalue4 < fvalue3)
          {
            item_b->f_24 = item_b->f_24 & 0xfffffffd;
          }
          else
          {
            frame.f_70 = frame.f_60;
            frame.f_6c = frame.f_5c;
            r2_fn_a_00346560(fvalue2, &frame.f_70);
            frame.f_50 = frame.f_70;
            frame.f_4c = frame.f_6c;
            r2_fn_b_00346c30(&frame.f_50, &frame.f_50, &frame.f_68);
            r2_fn_a_00346560(GenBitsF32(((u32)( 0x3f000000))), &frame.f_50);
            r2_fn_c_00346c0c((((void *)( arg))) + 8, (((void *)( arg))) + 8, &frame.f_50);
            r2_fn_00346c30((((void *)(((u8 *)(ref_b)) + (8)))), (((void *)(((u8 *)(ref_b)) + (8)))), &frame.f_50);
          }
          frame.f_54 = arg->f_40;
          frame.f_58 = arg->f_3c;
          ref_b = (((void *)(((u8 *)(ref_b)) + (0x3c))));
          r2_fn_a_00346c30(&frame.f_58, &frame.f_58, ref_b);
          fvalue2 = (float) r2_fn_00346bec(&frame.f_58, &frame.f_60);
          if (fvalue2 < 0.0f)
          {
            fvalue2 = (float) r2_fn_00346bcc(&frame.f_58, &frame.f_60);
            r2_fn_a_00346560(GenMulF(fvalue, fvalue2), &frame.f_60);
            r2_fn_b_00346c30(&frame.f_60, &frame.f_60, &frame.f_58);
            r2_fn_a_00346560(GenBitsF32(((u32)( 0x3f000000))), &frame.f_60);
            r2_fn_a_00346c0c(&arg->f_3c, &arg->f_3c, &frame.f_60);
            r2_fn_00346c30(ref_b, ref_b, &frame.f_60);
          }
          goto label_1;
        }
        slot = item_b->f_24;
      }
      else
      {
        slot = item_b->f_24;
      }
      item_b->f_24 = slot & 0xfffffffd;
    }
    label_1:
    index_a = index_a + 1;

    item_b = (((GenObj_tailfin_000a8d24_tmp4 *)(void *)(((u8 *)(item_b)) + (0x44))));
    if (index_a == 8)
    {
      return;
    }
  }
  while (1);
}
