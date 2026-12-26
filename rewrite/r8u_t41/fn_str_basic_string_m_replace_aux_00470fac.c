/* GT PSP EBOOT 0x00470fac - basic_string replace a range with repeated characters. */
#include "r8u_t41.h"

struct R8uT41String *fn_str_basic_string_m_replace_aux_00470fac(struct R8uT41String *self, u32 pos, u32 removed, u32 added, s8 character)
{
  struct R8uT41Buffer *buffer;
  u8 *data;
  u32 length;

  data = GT_LOAD_P(u8, self->data);
  buffer = (struct R8uT41Buffer *)(data - 12);
  length = buffer->length;
  if (added > 0x3ffffffcu - (length - removed))
  {
    r8u_t41_h_00356ddc(r8u_t41_str_004b18b8);
    return self;
  }
  r8u_t41_h_00470b68(self, pos, removed, added);
  if (added != 0)
  {
    data = GT_LOAD_P(u8, self->data);
    if (added == 1)
    {
      data[pos] = (u8)character;
    }
    else
    {
      r8u_t41_h_00332018(data + pos, (u32)(s32)character, added);
    }
  }
  return self;
}
