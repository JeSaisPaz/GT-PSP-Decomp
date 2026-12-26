/* GT PSP EBOOT 0x003ead1c - leaf helper */
#include "p2r9g_b15_00.h"
VtableObject_p2r9g_b15_00_004c13f8 *fn_str_basic_string_append_003ead1c(VtableObject_p2r9g_b15_00_004c13f8 *object, u8 *object2, u32 value3)
{
  /* basic_string::append(const char *s, size_t n); the rep header sits at data-0xc
     (length), data-8 (capacity), data-4 (refcount) */
  u8 *rep;
  s32 length;
  u32 capacity;
  u32 new_length;
  s32 offset;
  if (value3 != 0)
  {
    rep = GT_LOAD_P(u8, object->voidptr_0);
    length = *((s32 *) (rep + (-0xc)));
    if ((0x3ffffffcU - length) < value3)
    {
      capacity = FUN_73c9_00356ddc(gen_str_0049f454);
    }
    else
    {
      capacity = *((u32 *) (rep + (-8)));
    }
    new_length = value3 + length;
    if ((capacity < new_length) || (0 < (*((s32 *) (rep + (-4))))))
    {
      if ((object2 < rep) || ((rep + length) < object2))
      {
        FUN_003824ec(object, new_length);
      }
      else
      {
        /* the source lies inside this string: keep its offset across the reallocation */
        offset = object2 - rep;
        FUN_003824ec(object, new_length);
        object2 = GT_LOAD_P(u8, object->voidptr_0) + offset;
      }
      rep = GT_LOAD_P(u8, object->voidptr_0);
    }
    if (value3 == 1)
    {
      rep[*((s32 *) (rep + (-0xc)))] = *object2;
    }
    else
    {
      FUN_c4f7_00375a88(rep + (*((s32 *) (rep + (-0xc)))), object2, value3);
    }
    rep = GT_LOAD_P(u8, object->voidptr_0);
    *((u32 *) (rep + (-4))) = 0;
    *((u32 *) (rep + (-0xc))) = new_length;
    rep[new_length] = gen_u8_004b3430;
  }
  return object;
}
