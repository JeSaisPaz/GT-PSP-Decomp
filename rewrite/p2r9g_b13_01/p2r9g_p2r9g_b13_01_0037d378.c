/* GT PSP EBOOT 0x0037d378 - leaf helper */
#include "p2r9g_b13_01.h"
Arg1Object_3b4b84 *p2r9g_p2r9g_b13_01_0037d378(u32 value, Arg1Object_3b4b84 *value2, s32 value3, u32 value4)
{
  u32 word;
  void *aux_ptr;
  u32 *temp_ptr;
  s32 offset;
  temp_ptr = ((void *) value2) + 0x14;
  aux_ptr = 0;
  offset = value2->s32_10;
  do
  {
    aux_ptr = ((u8 *) aux_ptr) + 1;
    word = value4 + (((*temp_ptr) & 0xffff) * value3);
    value4 = (word >> 0x10) + (((*temp_ptr) >> 0x10) * value3);
    *temp_ptr = (value4 * 0x10000) + (word & 0xffff);
    value4 = value4 >> 0x10;
    temp_ptr = (u32 *) (((u8 *) temp_ptr) + 4);
  }
  while (((s32) (((u32) ((__UINTPTR_TYPE__) aux_ptr)))) < ((s32) (((u32) offset))));
  if (value4 != 0)
  {
    if (value2->s32_8 <= offset)
    {
      aux_ptr = (void *) FUN_c4a2_0037e260(value, value2->s32_4 + 1);
      FUN_8369_00375a88((void *) (((u8 *) aux_ptr) + 0xc), ((void *) value2) + 0xc, (value2->s32_10 * 4) + 8);
      FUN_3d38_0037e318(value, value2);
      value2 = aux_ptr;
    }
    *((u32 *) (((u8 *) (((void *) value2) + (offset * 4))) + 0x14)) = value4;
    value2->s32_10 = offset + 1;
  }
  return value2;
}
