/* GT PSP EBOOT 0x00448a60 - leaf helper */
#include "p3_v10_r8u_t08.h"
#include "../include/gt_div.h"
u32 p3v10_p3_v10_r8u_t08_00448a60(Arg0Object_fe04f2 *value, u32 value2)
{
  u32 word;
  u32 offset;
  u32 data_word;
  u32 field_value;
  offset = (value->s32_4 + 0x1fU) & 0xffffffe0;
  data_word = 0xffffffff;
  if ((offset <= value2) && ((field_value = value2 - offset, value2 < ((u32) (value->s32_4 + value->s32_8)))))
  {
    word = (value->s32_c + 0x1fU) & 0xffffffe0;
    data_word = 0xffffffff;
    if (gt_urem(field_value, word) == 0)
    {
      data_word = gt_udiv(field_value, word);
    }
  }
  return data_word;
}
