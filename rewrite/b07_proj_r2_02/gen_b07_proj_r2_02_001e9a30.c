/* GT PSP EBOOT 0x001e9a30 - leaf helper */
#include "b07_proj_r2_02.h"
u32 gen_b07_proj_r2_02_001e9a30(Arg0Object_1dd8d1 *value, Arg1Object_b293d0 *object2)
{
  u32 word;
  u32 data_word;
  u32 field_value;
  u32 *aux_ptr;
  Arg1Object_b293d0 *object_ptr;
  u32 *temp_ptr;
  FUN_00330880(gen_arru8_004f187c);
  value->f32_258 = GenBitsF32((u32) 0x3f800000);
  aux_ptr = ((void *) object2) + 0x800;
  object_ptr = ((void *) value) + 0x264;
  do
  {
    word = object2->u32_4;
    data_word = object2->u32_8;
    field_value = object2->u32_c;
    object_ptr->u32_0 = object2->u32_0;
    object2 = ((void *) object2) + 0x10;
    temp_ptr = ((void *) object_ptr) + 0x10;
    object_ptr->u32_4 = word;
    object_ptr->u32_8 = data_word;
    object_ptr->u32_c = field_value;
    object_ptr = (void *) temp_ptr;
  }
  while (((void *) object2) != aux_ptr);
  *temp_ptr = object2->u32_0;
  return FUN_00330b1c(gen_arru32_004f187c);
}
