/* GT PSP EBOOT 0x00301b1c - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_00301b1c(GenObj_2c_retry_arg0_007fd9 *object)
{
  u32 word;
  void *handle;
  u32 *cursor;
  u8 *cursor2;
  void *handle2;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  cursor2 = GT_LOAD_P(void, object->f_0);
  handle2 = cursor2 + (object->f_3c * 0x70);
  if (cursor2 != handle2)
  {
    cursor = (void *) (cursor2 + 0x6c);
    do
    {
      handle = ((void *) GT_LOAD_P(void, object->f_c)) + ((((*cursor) & 0x3fffff) >> 0xc) * 0x18);
      fvalue4 = ((float *) cursor)[-3];
      fvalue3 = ((float *) cursor)[-2];
      fvalue = (float) gen_callee_f0db89_003b7ec4(cursor2 + 0x30, handle);
      fvalue2 = (float) gen_callee_f0db89_003b7ec4(cursor2 + 0x3c, ((void *) handle) + 0xc);
      word = *cursor;
      fvalue = GenSubF(GenSubF(fvalue4, fvalue3), GenAddF(fvalue, fvalue2));
      if ((word & 0xffc00000) != 0xffc00000)
      {
        handle = ((void *) GT_LOAD_P(void, object->f_c)) + ((word >> 0x16) * 0x18);
        fvalue2 = (float) gen_callee_f0db89_003b7ec4(cursor2 + 0x48, handle);
        fvalue3 = (float) gen_callee_f0db89_003b7ec4(cursor2 + 0x54, ((void *) handle) + 0xc);
        word = *cursor;
        fvalue = GenSubF(fvalue, GenAddF(fvalue2, fvalue3));
      }
      if ((word & 0xfff) == 0xfff)
      {
        fvalue2 = ((float *) cursor)[-1];
        if ((((float *) cursor)[-1]) <= fvalue)
        {
          fvalue2 = fvalue;
        }
      }
      else
      {
        fvalue3 = GenMulF(*((float *) (((void *) (((void *) GT_LOAD_P(void, object->f_0)) + ((word & 0xfff) * 0x70))) + 0x60)), ((float *) cursor)[-1]);
        fvalue2 = GenNegF(fvalue3);
        if (GenNegF(fvalue3) <= fvalue)
        {
          fvalue2 = fvalue;
        }
        if (fvalue3 <= fvalue2)
        {
          fvalue2 = fvalue3;
        }
      }
      fvalue4 = GenSubF(fvalue2, fvalue4);
      ((float *) cursor)[-3] = fvalue2;
      gen_callee_db4d23_003017f0(fvalue4, ((void *) GT_LOAD_P(void, object->f_c)) + ((((*cursor) & 0x3fffff) >> 0xc) * 0x18), cursor2);
      if (((*cursor) & 0xffc00000) != 0xffc00000)
      {
        gen_callee_db4d23_003017f0(fvalue4, ((void *) GT_LOAD_P(void, object->f_c)) + (((*cursor) >> 0x16) * 0x18), cursor2 + 0x18);
      }
      cursor2 = cursor2 + 0x70;
      cursor = ((void *) cursor) + 112;
    }
    while (handle2 != cursor2);
  }
  return;
}
