/* GT PSP EBOOT 0x000ab1d0 - release object's buffers and element array */
#include "r2_rem_ops.h"

void r2_rem_000ab1d0_op(R2RemAb1Obj *self)
{
  R2RemAb1Elem *cur;
  s32 count;

  self->f_4 = 0;
  if (GT_LOAD_P(void, self->ptr_c) != 0)
  {
    r2_ext_00360654(gt_u32_from_ptr(GT_LOAD_P(void, self->ptr_c)));
    GT_STORE_P(self->ptr_c , 0);
  }
  if (GT_LOAD_P(void, self->ptr_8) != 0)
  {
    r2_ext_00360654(gt_u32_from_ptr(GT_LOAD_P(void, self->ptr_8)));
    GT_STORE_P(self->ptr_8 , 0);
  }
  if (GT_LOAD_P(R2RemAb1Elem, self->array_10) != 0)
  {
    __builtin_memcpy(&count, (u8 *)GT_LOAD_P(R2RemAb1Elem, self->array_10) - 4, sizeof count);
    cur = GT_LOAD_P(R2RemAb1Elem, self->array_10) + count;
    if (cur != GT_LOAD_P(R2RemAb1Elem, self->array_10))
    {
      do
      {
        R2RemAb1Elem *prev = cur - 1;
        cur = prev;
        GT_LOAD_FN(R2RemAb1ElemFn, GT_LOAD_P(GT_FNPTR32(R2RemAb1ElemFn), prev->vtable)[0])(prev);
      } while (GT_LOAD_P(R2RemAb1Elem, self->array_10) != cur);
    }
    r2_ext_00360654(gt_u32_from_ptr((u8 *)cur - 4));
    GT_STORE_P(self->array_10 , 0);
  }
}
