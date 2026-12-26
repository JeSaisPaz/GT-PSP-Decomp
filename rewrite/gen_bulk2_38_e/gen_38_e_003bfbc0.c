/* GT PSP EBOOT 0x003bfbc0 - release the embedded buffer and reset the object through its base destructor */
#include "gen_bulk2_38_e.h"

void gen_38_e_003bfbc0(GenObj_38_e_arg0_5e4e02 *object)
{
  u8 cleanup_context[16] __attribute__((aligned(16)));
  void *allocation;
  s32 release_status;

  allocation = (u8 *)GT_LOAD_P(void, object->f_4) - 0xc;
  GT_STORE_P(object->f_0 , gen_tbl_004c0f08);
  if ((allocation != gen_arru32_00571298) &&
      ((release_status = (s32)gen_callee2_0035c804((u8 *)GT_LOAD_P(void, object->f_4) - 4, 0xffffffff), release_status < 1)))
  {
    gen_callee_0038f554(allocation, cleanup_context);
  }
  GT_STORE_P(object->f_0 , gen_tbl_004bbf70);
  gen_callee_00360654(object);
  return;
}
