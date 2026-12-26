/* GT PSP EBOOT 0x002e23e0 - leaf helper */
#include "p2r9g_b11_00.h"
void p2r9g_p2r9g_b11_00_002e23e0(float fvalue)
{
  u32 word;
  LocalView_p2r9g_b11_00_002e23e0_tmp2 *object_ptr;
  LocalView_p2r9g_b11_00_002e23e0_tmp3 *item_ptr;
  fvalue = GenMulF(fvalue, gen_fdata_004b2134);
  object_ptr = 0;
  if ((-1) < (*((s32 *) (((u8 *) GT_LOAD_P(void, gen_ptr_0053c938)) + 8))))
  {
    object_ptr = GT_LOAD_P(void, gen_ptr_0053c938);
  }
  do
  {
    if (object_ptr == 0)
    {
      return;
    }
    word = object_ptr->u32_c;
    object_ptr->u32_c = word & 0xfffffebf;
    if ((word & 0x204) == 0)
    {
      item_ptr = (LocalView_p2r9g_b11_00_002e23e0_tmp3 *) ((__INTPTR_TYPE__) gt_fpu_trunc_w(fvalue));
      if ((GT_LOAD_P(LocalView_p2r9g_b11_00_002e23e0_tmp3, object_ptr->ptr_10)->u16_72 & 0x400) != 0)
      {
        item_ptr = (LocalView_p2r9g_b11_00_002e23e0_tmp3 *) ((__INTPTR_TYPE__) ((gt_fpu_trunc_w(fvalue) * ((s32) GT_LOAD_P(LocalView_p2r9g_b11_00_002e23e0_tmp3, object_ptr->ptr_10)->s16_84)) >> 0xc));
      }
      FUN_002e2268(object_ptr, item_ptr);
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002e23e0_tmp3, object_ptr->ptr_18);
      if (item_ptr->s32_8 < 0)
      {
        item_ptr = 0;
      }
      if (item_ptr == 0)
      {
        object_ptr->u32_c = object_ptr->u32_c & 0xfffffffd;
        goto label_1;
      }
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002e23e0_tmp2, object_ptr->ptr_4);
    }
    else
    {
      label_1:
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002e23e0_tmp2, object_ptr->ptr_4);

    }
    if (object_ptr->s32_8 < 0)
    {
      object_ptr = 0;
    }
  }
  while (1);
}
