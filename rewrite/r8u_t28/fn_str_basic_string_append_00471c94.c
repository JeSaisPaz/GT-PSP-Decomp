/* GT PSP EBOOT 0x00471c94 - leaf helper */
#include "r8u_t28.h"

s32 *fn_str_basic_string_append_00471c94(GenObj_t28_arg0_9eba0d *object, GT_PTR32(u8) *object2, u32 value3, u32 value4)
{
  u32 offset;
  s32 offset2;
  u8 *cursor;
  u8 *cursor2;
  cursor = GT_LOAD_P(u8, *object2);
  if ((*((u32 *) (void *) (cursor + (-0xc)))) < value3)
  {
    gen_callee2_00356edc(gen_str_004b191c);
  }
  offset = (*((u32 *) (void *) (cursor + (-0xc)))) - value3;
  if (offset <= value4)
  {
    value4 = offset;
  }
  if (value4 != 0)
  {
    cursor2 = (u8 *) GT_LOAD_P(void, object->f_0);
    offset2 = *((s32 *) (void *) (cursor2 + (-0xc)));
    offset = value4 + offset2;
    if (((*((u32 *) (void *) (cursor2 + (-8)))) < offset) || (0 < (*((s32 *) (void *) (cursor2 + (-4))))))
    {
      gen_callee_00471840(object, offset);
      cursor = GT_LOAD_P(u8, *object2);
      cursor2 = (u8 *) GT_LOAD_P(void, object->f_0);
      offset2 = *((s32 *) (void *) (cursor2 + (-0xc)));
    }
    if (value4 == 1)
    {
      *((u8 *) (cursor2 + offset2)) = *((u8 *) (cursor + value3));
    }
    else
    {
      gen_callee_00375a88(cursor2 + offset2, cursor + value3, value4);
    }
    cursor = (u8 *) GT_LOAD_P(void, object->f_0);
    *((u32 *) (void *) (cursor + (-4))) = 0;
    *((u32 *) (void *) (cursor + (-0xc))) = offset;
    *((u8 *) (cursor + (s32) offset)) = gen_u8_004d7e28;
  }
  return (s32 *) object;
}
