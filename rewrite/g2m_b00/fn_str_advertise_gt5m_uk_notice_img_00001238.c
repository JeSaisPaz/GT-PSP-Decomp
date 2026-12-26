/* GT PSP EBOOT 0x00001238 - leaf helper */
#include "g2m_b00.h"
void fn_str_advertise_gt5m_uk_notice_img_00001238(void)
{
  LocalView_g2m_b00_00001238_ptr *object_ptr;
  s32 state;
  LocalView_g2m_b00_00001238_ptr2 *item_ptr;
  GT_PTR32(u8) *aux_ptr;
  GT_PTR32(u8) *temp_ptr;
  object_ptr = (void *) fn_str_undefined_00345634(gen_data_00565524);
  state = FUN_192f_00331f60(object_ptr);
  if ((1 < state) && (GT_LOAD_P(void, gen_ptr_004d85b4) != 0))
  {
    temp_ptr = (void *) gen_tbl_004d85c8;
    aux_ptr = (void *) gen_tbl_004d85b8;
    item_ptr = GT_LOAD_P(void, gen_ptr_004d85b4);
    do
    {
      FUN_00378830(item_ptr, GT_LOAD_P(u8, *temp_ptr), 0x40);
      state = FUN_192f_00331f60(item_ptr);
      if (state < 0x16)
      {
        item_ptr = (void *) (GT_LOAD_P(u8, *aux_ptr));
      }
      else
        if (((s8) item_ptr->u8_13) == 'X')
      {
        if (((s8) item_ptr->u8_14) == 'X')
        {
          item_ptr->u8_13 = object_ptr->u8_0;
          item_ptr->u8_14 = object_ptr->u8_1;
          item_ptr = (void *) (GT_LOAD_P(u8, *aux_ptr));
        }
        else
        {
          item_ptr = (void *) (GT_LOAD_P(u8, *aux_ptr));
        }
      }
      else
      {
        item_ptr = (void *) (GT_LOAD_P(u8, *aux_ptr));
      }
      temp_ptr = (GT_PTR32(u8) *) (((u8 *) temp_ptr) + 4);
      aux_ptr = (GT_PTR32(u8) *) (((u8 *) aux_ptr) + 4);
    }
    while (item_ptr != 0);
  }
  return;
}
