/* GT PSP EBOOT 0x003e44cc - leaf helper */
#include "gen_bulk2_3d_retry.h"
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

void gen_3d_retry_003e44cc(GenObj_3d_retry_arg0_487ca8 *object, s32 value2, GenObj_3d_retry_arg2_626013 *value3)
{
  u32 word;
  s32 offset;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  if (value2 != 0)
  {
    offset = 0;
    do
    {
      offset = offset + 1;
      if (object != 0)
      {
        word = value3->f_8;
        fvalue2 = value3->f_c;
        fvalue = value3->f_10;
        fvalue4 = value3->f_14;
        fvalue3 = value3->f_18;
        fvalue5 = value3->f_1c;
        object->f_4 = value3->f_4;
        object->f_8 = word;
        object->f_c = fvalue2;
        object->f_10 = fvalue;
        object->f_14 = fvalue4;
        object->f_18 = fvalue3;
        object->f_1c = fvalue5;
        GT_STORE_P(object->f_0 , gen_tbl_004cbc90);
        gen_callee_a0a278_001f6280(((void *) object) + 0x20, ((void *) value3) + 0x20);
        gen_callee_a0a278_001f6280(((void *) object) + 0x30, ((void *) value3) + 0x30);
      }
      object = ((void *) object) + 0x40;
    }
    while (value2 != offset);
  }
  return;
}
