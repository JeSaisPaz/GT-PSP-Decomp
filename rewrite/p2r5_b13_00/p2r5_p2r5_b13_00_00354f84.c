/* GT PSP EBOOT 0x00354f84 - leaf helper */
#include "p2r5_b13_00.h"
LocalView_p2r5_b13_00_00354f84_ptr2 *p2r5_p2r5_b13_00_00354f84(void)
{
  u32 *aux_ptr;
  LocalView_p2r5_b13_00_00354f84_ptr2 *object_ptr;
  u32 *temp_ptr;
  if (GT_LOAD_P(void, gen_ptr_005690d0) != 0)
  {
    GT_STORE_P(*((GT_PTR32(u32) *) (((u8 *) GT_LOAD_P(void, gen_ptr_005690d0)) + 0xc)), (u32 *) GT_LOAD_P(void, gen_ptr_00568e5c));
    GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 2);
  }
  object_ptr = (LocalView_p2r5_b13_00_00354f84_ptr2 *) GT_LOAD_P(void, gen_ptr_00568e5c);
  temp_ptr = (void *) (((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 4);
  aux_ptr = temp_ptr;
  *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = 0;
  GT_STORE_P(gen_ptr_00568e5c , (GT_PTR32(void) *) aux_ptr);
  GT_STORE_P(object_ptr->ptr_8 , temp_ptr);
  GT_STORE_P(object_ptr->voidptr_4 , GT_LOAD_P(void, gen_ptr_005690d0));
  object_ptr->u32_c = 0;
  GT_STORE_P(gen_ptr_005690d0 , (GT_PTR32(void) *) object_ptr);
  *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = 0x13000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[1] = 0x10000000;
  gen_data_00568e38 = 0;
  gen_data_00568e3c = 0;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[2] = 0x3c000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[4] = 0x3d000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[6] = 0x3d000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[8] = 0x3d000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[10] = 0x3d000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[0xc] = 0x3d000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[0xe] = 0x3d000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[3] = 0x3d3f8000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[5] = 0x3d000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[7] = 0x3d3f8000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[9] = 0x3d000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[0xb] = 0x3d3f8000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[0xd] = 0x3d000000;
  gen_data_00568e6c = 0xfff;
  GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 0xf);
  gen_data_00568e44 = 0x3ffff;
  gen_data_00568e48 = 0x3ffff;
  gen_u16_00569df8 = gen_u16_00569df8 | 7;
  gen_data_0056a0dc = 0;
  gen_data_0056a0d0 = 0;
  gen_data_0056a0d4 = 0;
  gen_data_0056a0d8 = 0;
  return object_ptr;
}
