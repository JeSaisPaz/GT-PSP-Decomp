/* GT PSP EBOOT 0x002e15d0 - leaf helper */
#include "g2m_b11.h"
void fn_sgxseq_002e15d0(u32 value, Arg1Object_446173 *value2, s32 value3)
{
  u8 word;
  s8 state;
  s32 status;
  s32 offset;
  offset = 0;
  state = value2->s8_55;
  while ((state == '\0') && (value2->s32_4c < 1))
  {
    status = GT_LOAD_FN(Vcall_002e15d0_1, value2->ptr_38)(value2);
    word = 0x3fff < offset;
    if (status < 1)
      break;
    offset = offset + 1;
    if (word)
      goto label_1;
    status = fn_sgxseq_002e0bb0(value, value2, 1);
    if (status == 0)
    {
      return;
    }
    state = value2->s8_55;
  }

  if (offset < 0x4000)
  {
    offset = GT_LOAD_FN(Vcall_002e15d0_1, value2->ptr_38)(value2);
    if (0 < offset)
    {
      value2->s32_4c = value2->s32_4c - value3;
      return;
    }
  }
  else
  {
    label_1:
    if ((gen_data_004dbb3c & 1) != 0)
    {
      fn_str_s_s_d_s_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048d45c, 0x818, gen_str_0048d6d8);
    }

  }
  value2->u8_55 = 1;
  return;
}
