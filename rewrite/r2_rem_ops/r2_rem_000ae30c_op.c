/* GT PSP EBOOT 0x000ae30c - destructor for list container, deleting self */
#include "r2_rem_ops.h"

void r2_rem_000ae30c_op(R2RemAeObj *self)
{
  R2RemAeElem *cur;
  s32 count;

  GT_STORE_P(self->vtable_0 , r2_data_004bf0a0);
  GT_STORE_P(self->vtable_4 , r2_data_004bf0b8);
  if (GT_LOAD_P(void, self->ptr_318) != 0)
    r2_ext_00360654(gt_u32_from_ptr(GT_LOAD_P(void, self->ptr_318)));
  self->f_31c = 0;
  GT_STORE_P(self->ptr_318 , 0);
  if (GT_LOAD_P(void, self->ptr_310) != 0)
    r2_ext_00360654(gt_u32_from_ptr(GT_LOAD_P(void, self->ptr_310)));
  self->f_314 = 0;
  GT_STORE_P(self->ptr_310 , 0);
  if (GT_LOAD_P(void, self->ptr_2f0) != 0)
    r2_ext_00360654(gt_u32_from_ptr(GT_LOAD_P(void, self->ptr_2f0)));
  self->f_2f4 = 0;
  GT_STORE_P(self->ptr_2f0 , 0);
  if (GT_LOAD_P(void, self->ptr_2e4) != 0)
    r2_ext_00360654(gt_u32_from_ptr(GT_LOAD_P(void, self->ptr_2e4)));
  self->f_2e8 = 0;
  GT_STORE_P(self->ptr_2e4 , 0);
  if (GT_LOAD_P(R2RemAeElem, self->arr_2dc) != 0)
  {
    __builtin_memcpy(&count, (u8 *)GT_LOAD_P(R2RemAeElem, self->arr_2dc) - 4, sizeof count);
    cur = GT_LOAD_P(R2RemAeElem, self->arr_2dc) + count;
    if (cur != GT_LOAD_P(R2RemAeElem, self->arr_2dc))
    {
      do
      {
        R2RemAeElem *prev = cur - 1;
        cur = prev;
        GT_LOAD_FN(R2RemAeElemFn, GT_LOAD_P(GT_FNPTR32(R2RemAeElemFn), prev->vtable)[0])(prev);
      } while (GT_LOAD_P(R2RemAeElem, self->arr_2dc) != cur);
    }
    r2_ext_00360654(gt_u32_from_ptr((u8 *)cur - 4));
  }
  self->f_2e0 = 0;
  GT_STORE_P(self->arr_2dc , 0);
  r2_ext_002ee0e8((u8 *)self + 4);
  GT_STORE_P(self->vtable_0 , r2_data_004bf1a0);
  r2_ext_00360654(gt_u32_from_ptr(self));
}
