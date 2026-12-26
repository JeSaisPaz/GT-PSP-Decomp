/* GT PSP EBOOT 0x00470dd8 - basic_string assign from a byte range. */
#include "r8u_t41.h"

struct R8uT41String *fn_str_basic_string_assign_00470dd8(struct R8uT41String *self, u8 *source, u32 count)
{
  struct R8uT41Buffer *buffer;
  u8 *data;
  u32 length;
  u32 offset;

  if (count > 0x3ffffffcu)
  {
    r8u_t41_h_00356ddc(r8u_t41_str_004b18a0);
    return self;
  }
  data = GT_LOAD_P(u8, self->data);
  buffer = (struct R8uT41Buffer *)(data - 12);
  length = buffer->length;
  if ((R8U_A(source) < R8U_A(data)) ||
      (R8U_A(data) + length < R8U_A(source)) ||
      (buffer->refs > 0))
  {
    return r8u_t41_h_00470d38(self, 0, length, source, count);
  }
  offset = R8U_A(source) - R8U_A(data);
  if (offset != 0)
  {
    if (offset < count)
    {
      r8u_t41_h_00375bac(data, source, count);
    }
    else if (count == 1)
    {
      data[0] = source[0];
    }
    else
    {
      r8u_t41_h_00375a88(data, source, count);
    }
  }
  data = GT_LOAD_P(u8, self->data);
  buffer = (struct R8uT41Buffer *)(data - 12);
  buffer->refs = 0;
  buffer->length = count;
  buffer->chars[count] = r8u_t41_u8_004d7e28;
  return self;
}
