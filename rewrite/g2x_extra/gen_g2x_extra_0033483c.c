/* GT PSP EBOOT 0x0033483c - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_0033483c(s32 value, s32 value2)
{
  LocalView_g2x_extra_0033483c_ptr *object_ptr;
  s32 offset;
  object_ptr = GT_LOAD_P(void, gen_ptr_005654d8);
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      GT_STORE_P(gen_ptr_005654d4 , (void *) gen_tbl_004d68e8);
      GT_STORE_P(gen_ptr_005654d8 , 0);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    GT_STORE_P(gen_ptr_005654d4 , (void *) gen_tbl_004d68f8);
    if ((GT_LOAD_P(void, gen_ptr_005654d8) != 0) && ((offset = ((u32 *) GT_LOAD_P(void, gen_ptr_005654d8))[1], ((u32 *) GT_LOAD_P(void, gen_ptr_005654d8))[1] = offset + (-1), (offset + (-1)) == 0)))
    {
      GT_LOAD_FN(Vcall_0033483c_1, GT_LOAD_P(Vtable_0033483c_ptr, object_ptr->ptr_0)->ptr_4)(object_ptr, gt_ptr_from_u32(value2));
      return;
    }
  }
  return;
}
