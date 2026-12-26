/* GT PSP EBOOT 0x00354ee4 - leaf helper */
#include "p2r9s_b13_00.h"
void p2r9s_p2r9s_b13_00_00354ee4(void)
{
  LocalView_p2r9s_b13_00_00354ee4_ptr *object_ptr;
  u32 *aux_ptr;
  FUN_00355ed0(gen_arru8_00569e70);
  GT_STORE_P(gen_ptr_005690d4 , GT_LOAD_P(void, gen_ptr_005690d0));
  aux_ptr = (void *) (((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 2);
  *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = 0xf000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[1] = 0xc000000;
  GT_STORE_P(gen_ptr_005690d0 , GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(void, gen_ptr_005690d0)) + 4))));
  if (GT_LOAD_P(void, gen_ptr_005690d0) != 0)
  {
    object_ptr = (void *) (GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((u8 *) GT_LOAD_P(void, gen_ptr_005690d0)) + 0xc))));
    object_ptr->u32_4 = (((u32) ((__UINTPTR_TYPE__) aux_ptr)) & 0xffffff) | 0x8000000;
    object_ptr->u32_0 = ((((u32) ((__UINTPTR_TYPE__) aux_ptr)) >> 0x18) << 0x10) | 0x10000000;
  }
  GT_STORE_P(gen_ptr_00568e5c , aux_ptr);
  if (gen_data_00568e64 == 0)
  {
    GenSync(0);
    sceKernelDcacheWritebackAll_00476ad8();
    return;
  }
  return;
}
