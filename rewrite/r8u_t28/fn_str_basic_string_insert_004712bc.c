/* GT PSP EBOOT 0x004712bc - leaf helper */
#include "r8u_t28.h"

u32 *fn_str_basic_string_insert_004712bc(GenObj_t28_arg0_f59bc8 *object, u32 value2, void *value3, u32 value4)
{
  u32 *handle;
  u32 offset;
  u8 *old;
  u8 *entry;
  u8 *src;
  u8 *dst;
  u8 *pos;
  s32 index;
  entry = GT_LOAD_P(u8, object->f_0);
  old = entry;
  offset = *((u32 *) (void *) (entry + (-0xc)));
  if (offset < value2)
  {
    gen_callee2_00356edc(gen_str_004b18f0);
  }
  if ((0x3ffffffcU - offset) < value4)
  {
    gen_callee_00356ddc(gen_str_004b18f0);
  }
  else
  {
    if (((void *) entry < value3) || ((void *) (entry + offset) < value3) || (0 < *((s32 *) (void *) (entry + (-4)))))
    {
      handle = gen_callee_00470d38(object, (s32) value2, 0, (u8 *) value3, (s32) value4);
      return handle;
    }
    gen_callee2_00470b68(object, (s32) value2, 0, (s32) value4);
    entry = GT_LOAD_P(u8, object->f_0);
    src = entry + ((s32) (r8u_ptr_word(value3) - r8u_ptr_word(old)));
    dst = src + value4;
    pos = entry + value2;
    if (pos < dst)
    {
      index = (s32) (pos - src);
      if (pos <= src)
      {
        if (value4 == 1)
        {
          *pos = *dst;
          return (u32 *) (void *) object;
        }
        gen_callee_00375a88(pos, dst, value4);
        return (u32 *) (void *) object;
      }
      if (index == 1)
      {
        *pos = *src;
      }
      else
      {
        gen_callee_00375a88(pos, src, (u32) index);
      }
      if ((value4 - (u32) index) == 1)
      {
        pos[index] = pos[value4];
        return (u32 *) (void *) object;
      }
      gen_callee3_00375a88((u32 *) (void *) (pos + index), pos + value4, value4 - (u32) index);
      return (u32 *) (void *) object;
    }
    if (value4 == 1)
    {
      *pos = *src;
      return (u32 *) (void *) object;
    }
    gen_callee3_00375a88((u32 *) (void *) pos, src, value4);
  }
  return (u32 *) (void *) object;
}
