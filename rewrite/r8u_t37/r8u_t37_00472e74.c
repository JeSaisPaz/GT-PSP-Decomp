/* GT PSP EBOOT 0x00472e74 - buffered character source: fetch, unread or push back. */
#include "r8u_t37.h"

u32 r8u_t37_00472e74(struct R8uT37Dec *decoder, u32 value, float fvalue3, float fvalue4, float fvalue5)
{
  struct R8uT37DecodePair pair;
  s32 saved;
  u32 result;
  s32 incoming;
  u32 ch;

  if (((decoder->f_2c & 8u) == 0) || decoder->f_82 != 0)
    return 0xffffffffu;
  saved = decoder->f_8c;
  if ((u32)(__UINTPTR_TYPE__)GT_LOAD_P(u8, decoder->f_4) < (u32)(__UINTPTR_TYPE__)GT_LOAD_P(u8, decoder->f_8))
  {
    decoder->f_8--;
    ch = *GT_LOAD_P(u8, decoder->f_8);
  }
  else
  {
    GT_LOAD_FN(GtFn_R8uT37DecVt_f_10, GT_LOAD_P(struct R8uT37DecVt, decoder->f_0)->f_10)(&pair, decoder, 0xffffffffu, 0xffffffffu, 1u, 0x18u, fvalue3, fvalue4, fvalue5);
    incoming = pair.f_0 == -1 ? pair.f_4 : pair.f_0;
    (void)incoming;
    ch = (u32)GT_LOAD_FN(GtFn_R8uT37DecVt_f_24, GT_LOAD_P(struct R8uT37DecVt, decoder->f_0)->f_24)(decoder);
    if (ch == 0xffffffffu)
      return 0xffffffffu;
  }
  result = 0;
  if (value != 0xffffffffu)
  {
    result = value;
    if (value != ch)
    {
      result = 0xffffffffu;
      if ((s8)saved == 0)
      {
        if (decoder->f_8c == 0)
        {
          u8 *slot = &decoder->f_83;
          GT_STORE_P(decoder->f_88 , GT_LOAD_P(u8, decoder->f_c));
          GT_STORE_P(decoder->f_84 , GT_LOAD_P(u8, decoder->f_8));
          GT_STORE_P(decoder->f_c , (u8 *)&decoder->f_84);
          decoder->f_8c = 1;
          GT_STORE_P(decoder->f_4 , slot);
          GT_STORE_P(decoder->f_8 , slot);
          decoder->f_81 = 1;
          *slot = (u8)value;
          result = value;
        }
        else
        {
          decoder->f_81 = 1;
          *GT_LOAD_P(u8, decoder->f_8) = (u8)value;
          result = value;
        }
      }
    }
  }
  return result;
}
