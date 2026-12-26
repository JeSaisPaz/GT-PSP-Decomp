/* GT PSP EBOOT 0x000b8b80 - adapted operation */
#include "r2_tail_ops.h"

float r2_tail_000b8b80_op(float fvalue, GenObj_t13_arg1_339b7f *ctx_b, float *ctx_c)
{
  GenObj_t13_000b8b80_tmp *item;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  item = GT_LOAD_P(GenObj_t13_000b8b80_tmp, ctx_b->f_4);
  fvalue4 = item->f_6c4;
  if (item->f_5f8 == 0)
  {
    fvalue4 = GenNegF(fvalue4);
  }
  fvalue2 = 1.0f;
  fvalue3 = GenAddF(item->f_57c, item->f_580);
  if (0.0f < fvalue3)
  {
    fvalue2 = *(((float *)( ((((void *)( ((((void *)( GT_LOAD_P(void, ctx_b->f_0)))) + ((((u32)( item->f_5f8))) * 4))))) + 0x2f0))));
    fvalue4 = GenSubF(fvalue4, GenAddF(fvalue, 0.1388889f));
    fvalue2 = GenSubF(GenDivF(GenAddF(item->f_6ac, GenMulF(item->f_580, fvalue2)), GenMulF(fvalue3, fvalue2)), GenDivF(fvalue4, 1.388889f));
    if (1.0f < fvalue2)
    {
      fvalue2 = 1.0f;
    }
    else
      if (fvalue2 < 0.0f)
    {
      fvalue2 = 0.0f;
    }
    if (ctx_c != 0)
    {
      fvalue4 = GenSubF(fvalue4, 1.388889f);
      if (fvalue4 < 0.0f)
      {
        *ctx_c = 0.0f;
      }
      else
      {
        fvalue4 = GenDivF(fvalue4, 2.777778f);
        *ctx_c = fvalue4;
        if (1.0f < fvalue4)
        {
          *ctx_c = 1.0f;
        }
      }
    }
  }
  return fvalue2;
}
