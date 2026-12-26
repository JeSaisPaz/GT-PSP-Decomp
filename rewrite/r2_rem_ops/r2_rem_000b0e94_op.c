/* GT PSP EBOOT 0x000b0e94 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000b0e94_op(void)
{
  GenFrame_000b0e94 frame = {0};
  u32 *handle;
  u8 *cursor;
  cursor = GT_LOAD_P(void, gen_ptr_00571f60);
  if (GT_LOAD_P(void, gen_ptr_00571f60) != GT_LOAD_P(void, gen_ptr_00571f5c))
  {
    do
    {
      handle = (void *) (cursor + (-4));
      cursor = cursor + (-4);
      gen_callee_003ad534(*handle);
    }
    while (GT_LOAD_P(void, gen_ptr_00571f5c) != cursor);
  }
  gen_callee_003ad324(gen_arru8_00571f5c, GT_LOAD_P(void, gen_ptr_00571f5c), GT_LOAD_P(void, gen_ptr_00571f60));
  GT_STORE_P(gen_ptr_00571f68 , gen_arru8_00571f68);
  gen_data_00571f6c = 0;
  gen_data_00571f78 = 0;
  gen_data_00571f7c = 0;
  gen_data_00571f80 = 0;
  gen_data_00571f70 = 0;
  gen_callee_003ad304(GT_LOAD_P(void, gen_ptr_00571f5c), GT_LOAD_P(void, gen_ptr_00571f60), frame.f_20);
  if (GT_LOAD_P(void, gen_ptr_00571f5c) != 0)
  {
    gen_callee_00331254(gt_u32_from_ptr(GT_LOAD_P(void, gen_ptr_00571f5c)));
  }
  return;
}
