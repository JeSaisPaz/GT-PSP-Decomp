/* GT PSP EBOOT 0x0020f844 - leaf helper */
#include "p2r2_b08_00.h"
u32 gen_p2r2_b08_00_0020f844(Arg0Object_caa34f *object)
{
  u8 *object_bytes = (u8 *) object;
  GT_STORE_P(object->ptr_0 , gen_tbl_004cc418);
  FUN_002cb184(gen_data_004fbaac, 0);
  object->u8_41 = 1;
  FUN_0020f71c(object);
  FUN_00324c74(((void *) object) + 0x10);
  FUN_0031799c(object->u32_3c);
  FUN_0020eae0(object);
  FUN_002caf04(((void *) object) + 0x240);
  thunk_FUN_003306b4(((void *) object) + 0x200);
  FUN_00215dd4(((void *) object) + 0x178);
  FUN_00215dd4(((void *) object) + 0x140);
  FUN_003201a0(((void *) object) + 0xa0);
  FUN_00411d30((Arg0Object_caa34f *) (object_bytes + 92));
  thunk_FUN_003306b4((Arg0Object_caa34f *) (object_bytes + 16));
  FUN_001bd6c8(object);
  return thunk_FUN_2d65_00257c54(object, 0x7c0, 4);
}
