/* GT PSP EBOOT 0x001bbdf4 - leaf helper */
#include "p2_b06_01.h"
u32 gen_p2_b06_01_001bbdf4(Arg0Object_43b08d *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004c6568);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c67a8);
  sceKernelDeleteLwMutex_00324dc4(((void *) object) + 0x2b0);
  FUN_002579ec(((void *) object) + 0x264);
  FUN_00215dd4(((void *) object) + 0x22c);
  FUN_001de430(object);
  return thunk_FUN_2d65_00257c54(object, 0x2e0, 4);
}
