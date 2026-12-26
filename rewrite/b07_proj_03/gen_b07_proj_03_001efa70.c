/* GT PSP EBOOT 0x001efa70 - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001efa70(Arg0Object_8473cd *object)
{
  u8 *object_bytes = (u8 *) object;
  FUN_001de0d0(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c4288);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c44c4);
  GT_STORE_P(object->ptr_248 , gen_arru8_00570fdc);
  GT_STORE_P(object->ptr_22c , gen_arru8_00570fdc);
  GT_STORE_P(object->ptr_230 , gen_arru8_00570fdc);
  GT_STORE_P(object->ptr_234 , gen_arru8_00570fdc);
  GT_STORE_P(object->ptr_238 , gen_arru8_00570fdc);
  GT_STORE_P(object->ptr_23c , gen_arru8_00570fdc);
  GT_STORE_P(object->ptr_240 , gen_arru8_00570fdc);
  GT_STORE_P(object->ptr_244 , gen_arru8_00570fdc);
  thunk_FUN_d970_00257ab8(((void *) object) + 0x24c, gen_arrs32_004f2ed8);
  thunk_FUN_d970_00257ab8(((void *) object) + 0x250, gen_arrs32_004f2ed8);
  thunk_FUN_d970_00257ab8(((void *) object) + 0x254, gen_arrs32_004f2ed8);
  thunk_FUN_d970_00257ab8(((void *) object) + 0x258, gen_arrs32_004f2ed8);
  thunk_FUN_d970_00257ab8(((void *) object) + 0x25c, gen_arrs32_004f2ed8);
  thunk_FUN_d970_00257ab8(((void *) object) + 0x260, gen_arrs32_004f2ed8);
  thunk_FUN_d970_00257ab8((Arg0Object_8473cd *) (object_bytes + 612), gen_arrs32_004f2ed8);
  thunk_FUN_d970_00257ab8((Arg0Object_8473cd *) (object_bytes + 616), gen_arrs32_004f2ed8);
  object->f32_270 = GenBitsF32((u32) 0x41800000);
  object->u32_274 = 0;
  object->f32_26c = GenBitsF32((u32) 0x41800000);
  return;
}
