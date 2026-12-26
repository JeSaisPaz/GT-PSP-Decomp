/* GT PSP EBOOT 0x0041e68c - release two string buffers and install the base vtable */
#include "gen_bulk2_3d_v.h"

typedef struct __attribute__((aligned(16))) {
    u8 marker;
    u8 scratch[15];
} CleanupFrame_0041e68c;

void gen_3d_v_0041e68c(GenObj_3d_v_arg0_495225 *object)
{
  CleanupFrame_0041e68c frame;
  void *allocation;
  s32 release_status;

  GT_STORE_P(object->f_0 , gen_tbl_004cf6c0);
  allocation = (u8 *)GT_LOAD_P(void, object->f_1c) - 0xc;
  if (allocation != gen_arru32_00570fd0)
  {
    release_status = (s32)gen_callee_0035c804((u8 *)GT_LOAD_P(void, object->f_1c) - 4, 0xffffffff);
    if (release_status < 1)
    {
      gen_callee_0038142c(allocation, frame.scratch);
    }
  }
  allocation = (u8 *)GT_LOAD_P(void, object->f_18) - 0xc;
  if ((allocation != gen_arru32_00570fd0) &&
      ((release_status = (s32)gen_callee_0035c804((u8 *)GT_LOAD_P(void, object->f_18) - 4, 0xffffffff), release_status < 1)))
  {
    gen_callee_0038142c(allocation, &frame.marker);
  }
  GT_STORE_P(object->f_0 , gen_tbl_004cf680);
  return;
}
