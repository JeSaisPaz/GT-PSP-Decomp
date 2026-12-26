/* GT PSP EBOOT 0x00354218 - leaf helper */
#include "../../../../rewrite/p2r9g_b13_00/p2r9g_b13_00.h"
void p2r9g_p2r9g_b13_00_00354218(u32 value)
{
  u16 *aux_ptr;
  void *temp_ptr;
  u16 word;
  u16 data_word;
  void *call_ptr;
  u32 field_value;
  u16 raw_word;
  u32 bits;
  float value_f;
  FUN_00355118(gen_arru8_00568e00, 0x3c);
  data_word = gen_u16_00568eb2;
  word = gen_u16_00568eb0;
  temp_ptr = GT_LOAD_P(void, gen_ptr_00568e60);
  field_value = 0;
  bits = 1;
  if ((value & 2) != 0)
  {
    bits = 0x101;
    field_value = gen_data_00568ea4 & 0xffffff;
  }
  if ((value & 0x10) != 0)
  {
    bits = bits | 0x200;
    field_value = field_value | (gen_data_00568edc << 0x18);
  }
  raw_word = 0;
  if ((value & 4) != 0)
  {
    value_f = GenBitsF32((u32) (gt_fpu_bits(gen_data_00568ec4) * gt_fpu_bits(gen_data_00568ec8)));
    bits = bits | 0x400;
    if (gen_fdata_004b21d4 <= value_f)
    {
      value_f = GenSubF(value_f, gen_fdata_004b21d4);
    }
    raw_word = (u16) gt_fpu_trunc_w(value_f);
  }
  call_ptr = ((u8 *) GT_LOAD_P(void, gen_ptr_00568e60)) - 0x18;
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, gen_ptr_00568e60)) + (-0x14));
  GT_STORE_P(gen_ptr_00568e60 , call_ptr);
  *aux_ptr = 0;
  *((u16 *) (((u8 *) temp_ptr) + (-0x12))) = 0;
  *((u16 *) (((u8 *) temp_ptr) + (-0x10))) = raw_word;
  *((u32 *) (((u8 *) temp_ptr) + (-0xc))) = field_value;
  *((u16 *) (((u8 *) temp_ptr) + (-8))) = word;
  *((u16 *) (((u8 *) temp_ptr) + (-6))) = data_word;
  *((u16 *) (((u8 *) temp_ptr) + (-4))) = raw_word;
  *((u32 *) (((u8 *) temp_ptr) + (-0x18))) = field_value;
  *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = bits | 0xd3000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[1] = ((((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 0x18) << 0x10) | 0x10000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[2] = (((u32) ((__UINTPTR_TYPE__) call_ptr)) & 0xffffff) | 0x1000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[3] = 0x1280011c;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[4] = 0x4060002;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[5] = 0xd3000000;
  GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 6);
  return;
}
