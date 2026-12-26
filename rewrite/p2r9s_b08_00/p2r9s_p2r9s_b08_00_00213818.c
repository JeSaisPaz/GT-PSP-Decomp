/* GT PSP EBOOT 0x00213818 - leaf helper */
#include "p2r9s_b08_00.h"
u32 p2r9s_p2r9s_b08_00_00213818(void)
{
  Frame_00213818 frame;
  u32 result;
  LocalView_p2r9s_b08_00_00213818_ptr *object_ptr;
  s32 state;
  u8 *cursor;
  LocalView_p2r9s_b08_00_00213818_tmp4 *item_ptr;
  FUN_003304e0(gen_arru8_004f2250);
  object_ptr = (void *) FUN_00213698();
  if ((GT_LOAD_P(void, object_ptr->voidptr_0) != object_ptr) && (GT_LOAD_P(void, gen_ptr_004f2240) == 0))
  {
    object_ptr = (void *) FUN_00213698();
    item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
    if ((item_ptr != ((void *) gen_arru8_004f223c)) && ((FUN_003815e0(gen_arrs32_004f2244, ((void *) item_ptr) + 8), item_ptr != ((void *) gen_arru8_004f223c))))
    {
      if (item_ptr->s32_c != 0)
      {
        FUN_00257a08(item_ptr->s32_c);
      }
      if (gen_data_004f2248 == 0)
      {
        gen_data_004f2248 = item_ptr->s32_c;
      }
      else
      {
        FUN_00257930(gen_data_004f2248);
        gen_data_004f2248 = item_ptr->s32_c;
      }
    }
    object_ptr = (void *) FUN_00213698();
    item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
    FUN_00358094(item_ptr);
    if (item_ptr->s32_c == 0)
    {
      cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
    }
    else
    {
      FUN_00257930(item_ptr->s32_c);
      cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
    }
    if (((cursor + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(cursor + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(cursor + (-0xc), frame.slot_30);
    }
    thunk_FUN_00331254(item_ptr, 0x10, 4);
    result = gen_data_004f2244;
    object_ptr = (void *) FUN_0035e344(0x130);
    FUN_00309bf8(object_ptr);
    GT_STORE_P(object_ptr->ptr_0 , (Vtable_00213818_ptr *) gen_tbl_004cc5c0);
    item_ptr = (void *) FUN_0030aa48(object_ptr, result);
    if (item_ptr == 0)
    {
      GT_LOAD_FN(Vcall_00213818_1, GT_LOAD_P(Vtable_00213818_ptr, object_ptr->ptr_0)->ptr_4)(object_ptr);
    }
    else
    {
      object_ptr->s32_30 = (s32) gt_u32_from_ptr((const void *)gen_func_00213a0c);
      object_ptr->s32_34 = 0;
      object_ptr->u8_68 = 1;
      GT_STORE_P(gen_ptr_004f2240 , (void *) object_ptr);
      object_ptr->u8_10c = 1;
      object_ptr->u8_128 = 0;
      object_ptr->s32_124 = 0;
      object_ptr->s32_120 = 0;
      ((u32 *) GT_LOAD_P(void, gen_ptr_004f2240))[0x1f] = 0;
      object_ptr = (void *) GT_LOAD_P(void, gen_ptr_004f2240);
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_004f2240))[0x1d], (void *) ((void *) gen_code_00213428));
      object_ptr->s32_78 = 0;
      GT_LOAD_FN(Vcall_00213818_2, GT_LOAD_P(Vtable_00213818_gen_ptr_004f2240, ((LocalView_p2r9s_b08_00_00213818_gen_ptr_004f2240 *) GT_LOAD_P(void, gen_ptr_004f2240))->ptr_0)->ptr_8)(((LocalView_p2r9s_b08_00_00213818_gen_ptr_004f2240 *) GT_LOAD_P(void, gen_ptr_004f2240)));
    }
  }
  return FUN_0033057c(gen_arru8_004f2250);
}
