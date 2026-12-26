/* GT PSP EBOOT 0x003e2c50 - leaf helper */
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

void gen_3d_retry_003e2c50(GenObj_3d_retry_arg0_6d9f5e *object, s32 value2, GenObj_3d_retry_arg2_70d363 *value3)
{
  float fvalue;
  s32 offset;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  if (value2 != 0)
  {
    offset = 0;
    do
    {
      offset = offset + 1;
      if (object != 0)
      {
        fvalue3 = value3->f_c;
        fvalue2 = value3->f_10;
        fvalue5 = value3->f_14;
        fvalue4 = value3->f_18;
        fvalue6 = value3->f_1c;
        object->f_4 = value3->f_4;
        object->f_8 = value3->f_8;
        object->f_c = fvalue3;
        object->f_10 = fvalue2;
        object->f_14 = fvalue5;
        object->f_18 = fvalue4;
        object->f_1c = fvalue6;
        fvalue2 = value3->f_20;
        fvalue = value3->f_24;
        GT_STORE_P(object->f_0 , gen_tbl_004ca6e0);
        object->f_20 = fvalue2;
        object->f_24 = fvalue;
      }
      object = ((void *) object) + 0x28;
    }
    while (value2 != offset);
  }
  return;
}
