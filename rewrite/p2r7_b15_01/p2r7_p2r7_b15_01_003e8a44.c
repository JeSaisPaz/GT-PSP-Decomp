/* GT PSP EBOOT 0x003e8a44 - leaf helper */
#include "p2r7_b15_01.h"
u8 *p2r7_p2r7_b15_01_003e8a44(Arg0Object_be5130 *value, u8 *value2)
{
  void *aux_ptr;
  u32 word;
  u32 *cursor;
  u32 *scan_ptr;
  u8 *walk_ptr;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  u32 code_word;
  walk_ptr = GT_LOAD_P(void, value->voidptr_4);
  if ((value2 + 0x30) != walk_ptr)
  {
    aux_ptr = (void *) (__INTPTR_TYPE__) (((s32) ((u32) ((walk_ptr - (value2 + 0x30)) >> 4) * 0xaaaaaaabu)));
    scan_ptr = (void *) (value2 + 0x2c);
    if (aux_ptr != 0)
    {
      walk_ptr = 0;
      cursor = (void *) (value2 + 0x5c);
      do
      {
        field_value = cursor[-8];
        data_word = cursor[-7];
        word = cursor[-9];
        bits = cursor[-6];
        raw_word = cursor[-5];
        code_word = cursor[-4];
        scan_ptr[-10] = cursor[-10];
        walk_ptr = walk_ptr + 1;
        scan_ptr[-9] = word;
        scan_ptr[-8] = field_value;
        scan_ptr[-7] = data_word;
        scan_ptr[-6] = bits;
        scan_ptr[-5] = raw_word;
        scan_ptr[-4] = code_word;
        scan_ptr[-3] = cursor[-3];
        scan_ptr[-2] = cursor[-2];
        scan_ptr[-1] = cursor[-1];
        word = *cursor;
        cursor = (u32 *) (((u8 *) cursor) + 48);
        *scan_ptr = word;
        scan_ptr = (u32 *) (((u8 *) scan_ptr) + 48);
      }
      while (walk_ptr != aux_ptr);
      walk_ptr = GT_LOAD_P(void, value->voidptr_4);
    }
  }
  GT_STORE_P(value->ptr_4 , walk_ptr + (-0x30));
  GT_LOAD_FN(Vcall_003e8a44_1, GT_LOAD_P(Vtable_003e8a44_obj1, ((LocalView_p2r7_b15_01_003e8a44_obj1 *) (walk_ptr + (-0x30)))->ptr_0)->ptr_0)(walk_ptr + (-0x30), 0, 0, 0, gt_u32_from_ptr(value));
  return value2;
}
