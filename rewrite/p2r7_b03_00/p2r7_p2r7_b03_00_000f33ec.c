/* GT PSP EBOOT 0x000f33ec - leaf helper */
#include "p2r7_b03_00.h"
void p2r7_p2r7_b03_00_000f33ec(float value2, Arg0Object_d4b105 *value, void *value3)
{
  u8 *gen_arru32_004d97a0_bytes = (u8 *) gen_arru32_004d97a0;
  void *aux_ptr;
  aux_ptr = (void *) GT_LOAD_P(u8, gen_tbl_004d979c[((u32) value->u8_100) * 2]);
  if (aux_ptr == 0)
  {
    *((u32 *) (void *) (((u8 *) value) + 0x100)) &= 0xfffffeff;
    return;
  }
  if (((*((u32 *) (gen_arru32_004d97a0_bytes + (((u32) value->u8_100) * 8)))) & 1) != 0)
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (((void *) value) + (((s32) (*((u32 *) (gen_arru32_004d97a0_bytes + (((u32) value->u8_100) * 8))))) >> 1)))), aux_ptr);
  }
  ((FnPtr_000f33ec_ptr_0) aux_ptr)(value2, ((void *) value) + (((s32) (*((u32 *) (gen_arru32_004d97a0_bytes + (((u32) value->u8_100) * 8))))) >> 1), value3);
  return;
}
