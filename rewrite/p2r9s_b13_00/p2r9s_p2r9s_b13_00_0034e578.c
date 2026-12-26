/* GT PSP EBOOT 0x0034e578 - leaf helper */
#include "p2r9s_b13_00.h"
u32 p2r9s_p2r9s_b13_00_0034e578(Arg0Object_b83e6a *object)
{
  u8 *aux_ptr;
  u8 *temp_ptr;
  LocalView_p2r9s_b13_00_0034e578_ptr3 *object_ptr;
  LocalView_p2r9s_b13_00_0034e578_ptr4 *item_ptr;
  u32 offset;
  u32 delta;
  u32 distance;
  s32 stride;
  object_ptr = ((void *) object) + 0x18;
  item_ptr = (void *) gen_arru32_00569048;
  do
  {
    item_ptr->u32_0 = object_ptr->u32_0;
    item_ptr = (void *) (&item_ptr->u32_4);
    object_ptr = ((void *) object_ptr) + 4;
  }
  while (((void *) item_ptr) != ((void *) (&gen_arru32_00569048[11])));
  if (object->u32_0 == 0)
  {
    *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (object->u32_8 >> 8) | 0x48000000;
    ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[1] = (object->u32_c >> 8) | 0x49000000;
    stride = 0;
    delta = 0xa8000000;
    offset = 0xa0000000;
    ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[2] = (object->u32_10 >> 8) | 0x4a000000;
    object_ptr = ((void *) object) + 0x40;
    ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[3] = (object->u32_14 >> 8) | 0x4b000000;
    GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 4);
    distance = 0xb8000000;
    do
    {
      item_ptr = GT_LOAD_P(void, gen_ptr_00568e5c);
      item_ptr->u32_0 = offset | (object_ptr->u32_8 & 0xffffff);
      stride = stride + 1;
      offset = offset + 0x1000000;
      item_ptr->u32_4 = (delta | (((u32) object_ptr->u8_b) << 0x10)) | (((u16) object_ptr->u32_c) & 0x7ff);
      delta = delta + 0x1000000;
      aux_ptr = ((u8 *) object_ptr) + 0xf;
      temp_ptr = ((u8 *) object_ptr) + 0xe;
      object_ptr = (void *) (&object_ptr->u32_8);
      item_ptr->u32_8 = (distance | (((u32) (*aux_ptr)) << 8)) | ((u32) (*temp_ptr));
      GT_STORE_P(gen_ptr_00568e5c , ((void *) item_ptr) + 0xc);
      distance = distance + 0x1000000;
    }
    while (stride <= ((s32) ((u32) object->u8_22)));
    if (((u8) (((s8) object->u8_24) - 4U)) < 4)
    {
      *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (object->u32_44 & 0xffffff) | 0xb0000000;
      item_ptr->u32_10 = (((u32) object->u8_47) << 0x10) | 0xb1000000;
      GT_STORE_P(gen_ptr_00568e5c , (LocalView_p2r9s_b13_00_0034e578_ptr4 *) (((u8 *) item_ptr) + 20));
    }
    gen_data_0056907c = 0xfff;
  }
  else
  {
    *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = ((object->u32_0 >> 0x18) << 0x10) | 0x10000000;
    ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[1] = (object->u32_0 & 0xffffff) | 0xa000000;
    gen_data_0056907c = 0x800;
    GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 2);
  }
  gen_data_00569078 = 0xfff;
  gen_data_00568e6c = gen_data_00568e6c | 0x80;
  return gt_u32_from_ptr(&gen_data_00568e5c) - 0x5c;
}
