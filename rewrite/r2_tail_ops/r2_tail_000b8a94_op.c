/* GT PSP EBOOT 0x000b8a94 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000b8a94_op(GenObj_t15_arg0_ac5d8f *arg)
{
  u8 slot;
  u16 slot_b;
  GenObj_t15_000b8a94_tmp *item;
  float fvalue;
  float fvalue2;
  float fvalue3;
  item = GT_LOAD_P(GenObj_t15_000b8a94_tmp, arg->f_24);
  fvalue2 = GT_LOAD_P(GenObj_t15_GenObjNest_000b8a94_1, arg->f_8)->f_4f4;
  if (GT_LOAD_P(GenObj_t15_GenObjNest_000b8a94_2, arg->f_14)->f_0 != '\0')
  {
    slot_b = item->f_2;
    goto label_1;
  }
  slot = 0;
  if (((((u8)( (item->f_12 - 1U)))) < 2) && ((slot = 1, item->f_96 == '\0')))
  {
    slot = 0;
  }
  fvalue3 = item->f_28;
  if (slot)
  {
    fvalue = GT_LOAD_P(GenObj_t15_GenObjNest_000b8a94_1, arg->f_8)->f_530;
    slot_b = item->f_2;
    if (fvalue < fvalue3)
    {
      fvalue2 = GenAddF(fvalue2, fvalue);
      if (fvalue2 <= fvalue3)
      {
        fvalue3 = fvalue2;
      }
    }
    else
    {
      if ((slot_b & 0x100) != 0)
      {
        item->f_28 = fvalue3;
        goto label_1;
      }
      fvalue = GenAddF(fvalue, GenMulF(fvalue2, -2.0f));
      if (fvalue < fvalue3)
      {
        item->f_28 = fvalue3;
        goto label_1;
      }
      fvalue3 = fvalue;
    }
  }
  else
  {
    slot_b = item->f_2;
  }
  item->f_28 = fvalue3;
  label_1:
  if (0 < item->f_38)
  {
    item->f_38 = item->f_38 - 1;
  }

  if ((slot_b & 8) != 0)
  {
    item->f_30 = 0x3f800000;
  }
  return;
}
