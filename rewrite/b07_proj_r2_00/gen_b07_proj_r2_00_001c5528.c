/* GT PSP EBOOT 0x001c5528 - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001c5528(Arg0Object_f2a506 *object)
{
  u8 *object_bytes = (u8 *) object;
  GT_STORE_P(object->ptr_0 , gen_tbl_004b7888);
  FUN_003fd2fc(((void *) object) + 0x14, object->u32_1c);
  GT_STORE_P(object->ptr_24 , ((void *) object) + 0x18);
  GT_STORE_P(object->ptr_20 , ((void *) object) + 0x18);
  object->u32_1c = 0;
  object->u32_28 = 0;
  fn_str_mgpbdata_0323_001c546c(object);
  FUN_003fdc34(((void *) object) + 0x48, object->u32_50);
  FUN_002579ec(((void *) object) + 0x40);
  FUN_002579ec(((void *) object) + 0x3c);
  FUN_002579ec((Arg0Object_f2a506 *) (object_bytes + 56));
  FUN_003fc980((Arg0Object_f2a506 *) (object_bytes + 48));
  FUN_003fd2fc((Arg0Object_f2a506 *) (object_bytes + 20), object->u32_1c);
  FUN_1eba_002740b0(object);
  thunk_FUN_00331254(object, 0x80, 4);
  return;
}
