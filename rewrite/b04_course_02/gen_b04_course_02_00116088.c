/* GT PSP EBOOT 0x00116088 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_00116088(Arg0Object_ef03e7 *object)
{
  u8 *object_bytes = (u8 *) object;
  u8 *aux_ptr;
  void *temp_ptr;
  FUN_00122d60(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c1ae8);
  object->u32_1f8 = 0;
  object->u32_1fc = 0;
  object->u32_200 = 0;
  FUN_001223ec(&object->voidptr_20c);
  GT_STORE_P(object->ptr_20c , gen_tbl_004c2198);
  FUN_001223ec(&object->voidptr_238);
  GT_STORE_P(object->ptr_238 , gen_tbl_004c2150);
  FUN_001223ec(&object->voidptr_268);
  GT_STORE_P(object->ptr_268 , gen_tbl_004c2198);
  FUN_001223ec(&object->voidptr_294);
  GT_STORE_P(object->ptr_294 , gen_tbl_004c2150);
  FUN_00122398(((void *) object) + 0x2c4);
  FUN_00122398(((void *) object) + 0x2f0);
  FUN_00122398((Arg0Object_ef03e7 *) (object_bytes + 796));
  FUN_00122398((Arg0Object_ef03e7 *) (object_bytes + 840));
  FUN_00122398((Arg0Object_ef03e7 *) (object_bytes + 884));
  FUN_00122398((Arg0Object_ef03e7 *) (object_bytes + 928));
  FUN_001223ec((Arg0Object_ef03e7 *) (object_bytes + 972));
  GT_STORE_P(object->ptr_3cc , gen_tbl_004c21e0);
  gen_u8_004ee12c = 0;
  FUN_00122514((Arg0Object_ef03e7 *) (object_bytes + 524), gen_arru8_004d9b38, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
  FUN_00122514((Arg0Object_ef03e7 *) (object_bytes + 616), gen_arru8_004d9b38, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
  FUN_00122488((Arg0Object_ef03e7 *) (object_bytes + 708), gen_arrs32_004d9b68, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
  FUN_00122488((Arg0Object_ef03e7 *) (object_bytes + 752), gen_arrs32_004d9b50, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
  FUN_00122488((Arg0Object_ef03e7 *) (object_bytes + 796), gen_arrs32_004d9b98, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
  FUN_00122488((Arg0Object_ef03e7 *) (object_bytes + 840), gen_arrs32_004d9b98, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
  FUN_00122488((Arg0Object_ef03e7 *) (object_bytes + 884), gen_arrs32_004d9b80, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
  FUN_00122488(((Arg0Object_ef03e7 *) ((void *) object + 0x3a0)), gen_arrs32_004d9b80, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
  FUN_00122488(((Arg0Object_ef03e7 *) ((void *) object + 0x3cc)), gen_arrs32_004d9b20, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
  aux_ptr = (u8 *) GT_LOAD_P(void, gen_ptr_0048687c);
  object->f32_3f8 = GenBitsF32((u32) 0x3f800000);
  GT_STORE_P(object->ptr_410 , aux_ptr);
  object->u8_3fc = 1;
  object->u32_400 = 0;
  object->u32_404 = 0;
  object->u8_408 = 0;
  object->u32_40c = 0;
  temp_ptr = FUN_0035e344(0xf0);
  FUN_0011835c(temp_ptr);
  object->f32_414 = GenBitsF32((u32) 0x3dcccccd);
  GT_STORE_P(object->ptr_204 , temp_ptr);
  object->u32_208 = 0;
  return;
}
