/* GT PSP EBOOT 0x002c36e8 - leaf helper */
#include "r5_up105.h"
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

void r5_up105_002c36e8(float fvalue, GenObj_up105_arg1_03d903 *source)
{
  float fvalue2;
  callee_00330888(((void *) source) + 8);
  if (!((source->f_558) <= (0.0f)))
  {
    fvalue2 = 64.0f;
    if (source->f_565 == '\0')
    {
      source->f_55c = 0;
      if (0.015625f < fvalue)
      {
        fvalue2 = GenDivF(1.0f, fvalue);
      }
      source->f_560 = fvalue2;
      goto label_1;
    }
    source->f_558_u32 = GenBitsF32((u32) 0);
  }
  else
  {
    source->f_558_u32 = GenBitsF32((u32) 0);
  }
  source->f_55c = 0;
  source->f_560 = GenBitsF32((u32) 0);
  callee_002c366c(source, 0);
  label_1:
  callee_fc257e_00330b24(((void *) source) + 8);

  return;
}
