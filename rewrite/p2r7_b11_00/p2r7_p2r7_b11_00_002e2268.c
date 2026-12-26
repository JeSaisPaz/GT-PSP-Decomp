/* GT PSP EBOOT 0x002e2268 - leaf helper */
#include "p2r7_b11_00.h"
void p2r7_p2r7_b11_00_002e2268(Arg0Object_d805f6 *value, u32 value2)
{
  s8 state;
  u32 result;
  LocalView_p2r7_b11_00_002e2268_tmp2 *object_ptr;
  LocalView_p2r7_b11_00_002e2268_tmp3 *item_ptr;
  LocalView_p2r7_b11_00_002e2268_tmp4 *node_ptr;
  void *aux_ptr;
  node_ptr = (void *) GT_LOAD_P(LocalView_p2r7_b11_00_002e2268_tmp2, value->ptr_10);
  item_ptr = 0;
  if ((-1) < GT_LOAD_P(LocalView_p2r7_b11_00_002e2268_tmp3, value->ptr_18)->s32_8)
  {
    item_ptr = GT_LOAD_P(LocalView_p2r7_b11_00_002e2268_tmp3, value->ptr_18);
  }
  object_ptr = (void *) node_ptr;
  if (item_ptr != 0)
  {
    while (1)
    {
      aux_ptr = 0;
      if ((-1) < GT_LOAD_P(LocalView_p2r7_b11_00_NestedView_002e2268_1, item_ptr->ptr_4)->s32_8)
      {
        aux_ptr = GT_LOAD_P(LocalView_p2r7_b11_00_NestedView_002e2268_1, item_ptr->ptr_4);
      }
      item_ptr->s32_4c = item_ptr->s32_4c - gt_fpu_trunc_w(GenMulF(object_ptr->f32_fc, gen_fdata_004b2130));
      item_ptr->u8_84 = node_ptr->u8_e4 & 0xf0;
      item_ptr->u8_85 = node_ptr->u8_e5 & 0xf0;
      item_ptr->u8_86 = node_ptr->u8_e4 & 0xf;
      item_ptr->u8_87 = node_ptr->u8_e5 & 0xf;
      item_ptr->u8_88 = node_ptr->u8_e6;
      item_ptr->u8_89 = node_ptr->u8_e7;
      gen_data_0053c974 = 1;
      GT_LOAD_FN(Vcall_002e2268_1, item_ptr->ptr_28)(value, item_ptr, value2);
      gen_data_0053c974 = 0;
      result = FUN_002e4658((s32) item_ptr->s16_1a);
      if ((result & 0x40) == 0)
      {
        state = item_ptr->s8_55;
      }
      else
      {
        value->u32_c = value->u32_c | 0x40;
        state = item_ptr->s8_55;
      }
      if ((state != '\0') && ((result & 2) == 0))
      {
        FUN_002df4a8(item_ptr);
      }
      if (aux_ptr == 0)
        break;
      object_ptr = GT_LOAD_P(LocalView_p2r7_b11_00_002e2268_tmp2, value->ptr_10);
      item_ptr = aux_ptr;
    }

  }
  return;
}
