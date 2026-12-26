/* GT PSP EBOOT 0x00471af8 - basic_string append a byte range. */
#include "r8u_t41.h"

struct R8uT41String *fn_str_basic_string_append_00471af8(struct R8uT41String *self, u8 *source, u32 count)
{
  struct R8uT41Buffer *buffer;
  u8 *data;
  u32 length;
  u32 new_length;
  u32 offset;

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
    if ((R8U_A(source) < R8U_A(data)) || (R8U_A(data) + length < R8U_A(source)))
    {
      r8u_t41_h_00471840(self, new_length);
      data = GT_LOAD_P(u8, self->data);
    }
    else
    {
      offset = R8U_A(source) - R8U_A(data);
      r8u_t41_h_00471840(self, new_length);
      data = GT_LOAD_P(u8, self->data);
      source = data + (s32) offset;
    }
  }
  buffer = (struct R8uT41Buffer *)(data - 12);
  length = buffer->length;
  if (count == 1)
  {
    data[length] = source[0];
  }
  else
  {
    r8u_t41_h_00375a88(data + length, source, count);
  }
  data = GT_LOAD_P(u8, self->data);
  buffer = (struct R8uT41Buffer *)(data - 12);
  buffer->refs = 0;
  buffer->length = new_length;
  buffer->chars[new_length] = r8u_t41_u8_004d7e28;
  return self;
}
