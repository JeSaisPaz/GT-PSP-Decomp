/* GT PSP EBOOT 0x001fd3d8 - leaf helper */
#include "b07_proj_04.h"
void gen_b07_proj_04_001fd3d8(Arg0Object_11fb44 *value, Arg1Object_b1dd00 *value2)
{
  Frame_001fd3d8 frame;
  u32 word;
  u32 data_word;
  u32 field_value;
  void *aux_ptr;
  u32 result;
  FUN_6c6e_0016a9f4(value, value2);
  if (value2 != 0)
  {
    value->u32_110 = (value->u32_110 & 0xfffffffe) | (value2->u32_110 & 1);
    FUN_6c6e_003815e0(((void *) value) + 0x104, ((void *) value2) + 0x104);
    field_value = value->u32_110;
    word = value2->u32_110 & 2;
    value->u32_110 = (field_value & 0xfffffffd) | word;
    data_word = value2->u32_110 & 4;
    value->u32_110 = ((field_value & 0xfffffff9) | word) | data_word;
    value->u32_110 = (((field_value & 0xfffffff1) | word) | data_word) | (value2->u32_110 & 8);
    FUN_1eba_001b4ba0(((void *) value) + 0xe8);
    aux_ptr = GT_LOAD_P(void, value2->voidptr_f4);
    result = value->u32_f4;
    if (aux_ptr != 0)
    {
      do
      {
        FUN_422e_00273444(frame.slot_30, aux_ptr);
        FUN_6c6e_00165244(frame.slot_2c, frame.slot_30);
        FUN_002579ec(frame.slot_30);
        FUN_001b4c6c(((void *) value) + 0xe8, frame.slot_2c[0], result);
        FUN_002579ec(frame.slot_2c);
        aux_ptr = FUN_91c7_00164e68(aux_ptr);
      }
      while (aux_ptr != 0);
    }
  }
  return;
}
