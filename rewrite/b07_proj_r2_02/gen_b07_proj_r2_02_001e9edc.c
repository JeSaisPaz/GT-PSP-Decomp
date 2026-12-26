/* GT PSP EBOOT 0x001e9edc - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001e9edc(Arg0Object_1417d7 *value, s32 value2)
{
  LocalView_b07_proj_r2_02_001e9edc_fval *object_ptr;
  LocalView_b07_proj_r2_02_001e9edc_tmp *item_ptr;
  s32 offset;
  value->u8_a68 = 1;
  if (0 < (value2 + (-1)))
  {
    offset = 0;
    object_ptr = (void *) (&value->f32_268);
    item_ptr = (void *) value;
    do
    {
      offset = offset + 1;
      item_ptr->f32_a6c = GenSqrtF(GenAddF(GenMulF(GenSubF(object_ptr->f32_8, object_ptr->f32_0), GenSubF(object_ptr->f32_8, object_ptr->f32_0)), GenMulF(GenSubF(object_ptr->f32_c, object_ptr->f32_4), GenSubF(object_ptr->f32_c, object_ptr->f32_4))));
      item_ptr = ((void *) item_ptr) + 4;
      object_ptr = (void *) (&object_ptr->f32_8);
    }
    while ((value2 + (-1)) != offset);
  }
  value->u8_a68 = 0;
  return;
}
