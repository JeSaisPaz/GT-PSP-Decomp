/* GT PSP EBOOT 0x000b4234 - leaf helper */
#include "g2m_b02.h"
void gen_g2m_b02_000b4234(void)
{
  Frame_000b4234 frame;
  u32 *aux_ptr;
  u8 *cursor;
  cursor = GT_LOAD_P(void, gen_ptr_00571f60);
  if (GT_LOAD_P(void, gen_ptr_00571f60) != GT_LOAD_P(void, gen_ptr_00571f5c))
  {
    do
    {
      aux_ptr = (void *) (cursor + (-4));
      cursor = cursor + (-4);
      FUN_003ad534(*aux_ptr);
    }
    while (GT_LOAD_P(void, gen_ptr_00571f5c) != cursor);
  }
  FUN_003ad324(gen_arru8_00571f5c, GT_LOAD_P(void, gen_ptr_00571f5c), GT_LOAD_P(void, gen_ptr_00571f60));
  GT_STORE_P(gen_ptr_00571f68 , (void *) gen_arru8_00571f68);
  gen_data_00571f6c = 0;
  gen_data_00571f78 = 0;
  gen_data_00571f7c = 0;
  gen_data_00571f80 = 0;
  gen_data_00571f70 = 0;
  FUN_003ad304(GT_LOAD_P(void, gen_ptr_00571f5c), GT_LOAD_P(void, gen_ptr_00571f60), frame.slot_20);
  if (GT_LOAD_P(void, gen_ptr_00571f5c) != 0)
  {
    FUN_00331254(GT_LOAD_P(void, gen_ptr_00571f5c));
  }
  return;
}
