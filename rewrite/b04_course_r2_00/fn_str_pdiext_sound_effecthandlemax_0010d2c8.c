/* GT PSP EBOOT 0x0010d2c8 - leaf helper */
#include "b04_course_r2_00.h"
void fn_str_pdiext_sound_effecthandlemax_0010d2c8(s32 value, s32 value2)
{
  LocalView_b04_course_r2_00_0010d2c8_ptr *object_ptr;
  s32 offset;
  LocalView_b04_course_r2_00_0010d2c8_ptr2 *item_ptr;
  s32 delta;
  u32 *aux_ptr;
  LocalView_b04_course_r2_00_0010d2c8_ptr4 *node_ptr;
  s32 distance;
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      FUN_00380c84(gen_arru32_004edc1c, gen_str_0049d8ec, 0x300);
      FUN_00380c84(gen_arru32_004edc08, gen_str_0049d90c, 0x80);
      gen_data_004edbf8 = GenBitsF32(0xbf3504f3);
      gen_data_004edbec = GenBitsF32(0x3f3504f3);
      gen_data_004edc04 = 0;
      gen_data_004edbe0 = 1.0f;
      gen_data_004edbc0 = -1.0f;
      gen_data_004edbcc = 1.0f;
      gen_data_004edbd4 = 0;
      gen_data_004edbfc = 0;
      gen_data_004edc00 = 1.0f;
      gen_data_004edbf4 = GenBitsF32(0x3f3504f3);
      gen_data_004edbe8 = GenBitsF32(0x3f3504f3);
      gen_data_004edbdc = 0;
      gen_data_004edbf0 = 0;
      gen_data_004edbe4 = 0;
      gen_data_004edbd8 = 0;
      gen_data_004edba8 = -1.0f;
      gen_data_004edbac = 0;
      gen_data_004edbb0 = 0;
      gen_data_004edbb4 = 1.0f;
      gen_data_004edbb8 = 0;
      gen_data_004edbbc = 0;
      gen_data_004edbc4 = 0;
      gen_data_004edbc8 = 0;
      gen_data_004edbd0 = 0;
      FUN_0010d214(gen_arru32_004edb84);
      FUN_0010d214(gen_arru32_004edb68);
      FUN_0010d214(gen_arru32_004edb4c);
      FUN_0010d214(gen_arru32_004edb30);
      aux_ptr = gen_arru32_004edb10;
      do
      {
        node_ptr = (LocalView_b04_course_r2_00_0010d2c8_ptr4 *) (((u8 *) aux_ptr) + 8);
        FUN_0010d244(aux_ptr);
        aux_ptr = (void *) node_ptr;
      }
      while (((void *) node_ptr) != ((void *) gen_arru32_004edb30));
      aux_ptr = gen_arru32_004e6190;
      do
      {
        distance = 3;
        node_ptr = (void *) aux_ptr;
        do
        {
          node_ptr->u8_f = 0;
          item_ptr = ((void *) node_ptr) + 0x20;
          delta = 8;
          node_ptr->u32_10 = 0;
          node_ptr->u32_14 = 0;
          node_ptr->u32_18 = 0x3f800000;
          node_ptr->u32_1c = 0x3f800000;
          node_ptr->u8_0 = 0;
          do
          {
            offset = 4;
            object_ptr = (void *) item_ptr;
            do
            {
              offset = offset + (-1);
              object_ptr->u32_0 = 0;
              object_ptr->u32_4 = 0;
              object_ptr->u32_8 = 0;
              object_ptr->u32_c = 0;
              object_ptr = ((void *) object_ptr) + 0x10;
            }
            while (offset != 0);
            delta = delta + (-1);
            GT_STORE_P(item_ptr->ptr_40 , item_ptr);
            item_ptr->u8_44 = 0;
            item_ptr->u8_45 = 4;
            item_ptr->u8_46 = 0;
            item_ptr->u8_47 = 0;
            item_ptr->u8_48 = 0;
            item_ptr->u8_49 = 0;
            item_ptr = ((void *) item_ptr) + 0x4c;
          }
          while (delta != 0);
          distance = distance + (-1);
          node_ptr->u8_280 = 0;
          node_ptr->u8_281 = 0;
          node_ptr = ((void *) node_ptr) + 0x288;
        }
        while (distance != 0);
        aux_ptr = (u32 *) (((u8 *) aux_ptr) + 1944);
      }
      while (aux_ptr != gen_arru32_004edb10);
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    FUN_00380d4c(gen_arru32_004edc08);
    FUN_00380d4c(gen_arru32_004edc1c);
    return;
  }
  return;
}
