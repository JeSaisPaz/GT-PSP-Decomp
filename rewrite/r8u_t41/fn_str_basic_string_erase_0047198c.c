/* GT PSP EBOOT 0x0047198c - basic_string append a repeated character. */
#include "r8u_t41.h"

struct R8uT41String *fn_str_basic_string_erase_0047198c(struct R8uT41String *self, u32 count, s8 character)
{
  struct R8uT41Buffer *buffer;
  u8 *data;
  u32 length;
  u32 new_length;

  if (count == 0)
    return self;
  data = GT_LOAD_P(u8, self->data);
  buffer = (struct R8uT41Buffer *)(data - 12);
  length = buffer->length;
  if (0x3ffffffcu - length < count)
  {
    r8u_t41_h_00356ddc(r8u_t41_str_004b191c);
    return self;
  }
  new_length = count + length;
  if ((buffer->capacity < new_length) || (buffer->refs > 0))
  {
    r8u_t41_h_00471840(self, new_length);
    data = GT_LOAD_P(u8, self->data);
    buffer = (struct R8uT41Buffer *)(data - 12);
    length = buffer->length;
  }
  if (count == 1)
  {
    data[length] = (u8)character;
  }
  else
  {
    r8u_t41_h_00332018(data + length, (u32)(s32)character, count);
  }
  data = GT_LOAD_P(u8, self->data);
  buffer = (struct R8uT41Buffer *)(data - 12);
  buffer->refs = 0;
  buffer->length = new_length;
  buffer->chars[new_length] = r8u_t41_u8_004d7e28;
  return self;
}
