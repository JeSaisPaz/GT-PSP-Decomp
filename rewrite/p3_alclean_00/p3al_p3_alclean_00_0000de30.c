/* GT PSP EBOOT 0x0000de30 - leaf helper */
#include "p3_alclean_00.h"
void p3al_p3_alclean_00_0000de30(Arg0Object_c3414a *value, u32 value2)
{
  Frame_0000de30 frame;
  LocalView_p3_alclean_00_0000de30_tmp *object_ptr;
  LocalView_p3_alclean_00_0000de30_ptr *item_ptr;
  void *aux_ptr;
  void *temp_ptr;
  u32 offset;
  LocalView_p3_alclean_00_0000de30_tmp5 *node_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  if (value2 < value->u32_290)
  {
    value2 = value2 / 1000;
    if (value2 != value->u32_294)
    {
      aux_ptr = GT_LOAD_P(LocalView_p3_alclean_00_NestedView_0000de30_2, value->ptr_178);
      value->u32_294 = value2;
      FUN_3e18_00265b3c(frame.slot_40, gen_str_00494878);
      FUN_00165160(frame.slot_3c);
      FUN_00277fd0(aux_ptr, frame.slot_3c, frame.slot_40);
      node_ptr = 0;
      if (GT_LOAD_P(LocalView_p3_alclean_00_0000de30_tmp5, frame.slot_3c[0]) != 0)
      {
        node_ptr = GT_LOAD_P(LocalView_p3_alclean_00_0000de30_tmp5, frame.slot_3c[0]);
      }
      FUN_002579ec(frame.slot_3c);
      FUN_00265d68(frame.slot_40);
      if (node_ptr != 0)
      {
        object_ptr = FUN_001d9c94(node_ptr);
        temp_ptr = &value->ptr_224;
        if (object_ptr != ((void *) 10))
        {
          node_ptr->u32_e8 = 6;
          FUN_001da054(node_ptr, 10);
          FUN_001da1bc(node_ptr, 10);
          ratio_f = 0.0f;
          value_f = (float) FUN_93c9_0000a024(0.0f, 0.0f, temp_ptr, node_ptr, 6, 0x30);
          value_f = GenAddF(value_f, ratio_f);
          scale_f = (float) FUN_b30d_0000a024(value_f, ratio_f, temp_ptr, node_ptr, 4, 0x30);
          value_f = GenAddF(value_f, scale_f);
          scale_f = (float) FUN_b30d_0000a024(value_f, ratio_f, temp_ptr, node_ptr, 8, 0x3a);
          value_f = GenAddF(value_f, scale_f);
          scale_f = (float) FUN_b30d_0000a024(value_f, ratio_f, temp_ptr, node_ptr, 2, 0x30);
          FUN_b30d_0000a024(GenAddF(value_f, scale_f), ratio_f, temp_ptr, node_ptr, 0, 0x30);
        }
        object_ptr = (LocalView_p3_alclean_00_0000de30_tmp *) (((u8 *) GT_LOAD_P(LocalView_p3_alclean_00_0000de30_ptr, value->ptr_224)) + (((GenSrem(value2, 10) - (gt_fpu_trunc_w(GT_LOAD_P(LocalView_p3_alclean_00_0000de30_ptr, value->ptr_224)->f32_8) + (-1))) * 0x10)));
        FUN_e465_001d7078(gt_fpu_from_bits(object_ptr->u32_300), gt_fpu_from_bits(object_ptr->u32_304), gt_fpu_from_bits(object_ptr->u32_308), gt_fpu_from_bits(object_ptr->u32_30c), node_ptr, 0);
        offset = (value2 / 10) / 6;
        object_ptr = (LocalView_p3_alclean_00_0000de30_tmp *) (((u8 *) GT_LOAD_P(LocalView_p3_alclean_00_0000de30_ptr, value->ptr_224)) + (((GenSrem(value2 / 10, 6) - (gt_fpu_trunc_w(GT_LOAD_P(LocalView_p3_alclean_00_0000de30_ptr, value->ptr_224)->f32_8) + (-1))) * 0x10)));
        FUN_e465_001d7078(gt_fpu_from_bits(object_ptr->u32_300), gt_fpu_from_bits(object_ptr->u32_304), gt_fpu_from_bits(object_ptr->u32_308), gt_fpu_from_bits(object_ptr->u32_30c), node_ptr, 2);
        object_ptr = (LocalView_p3_alclean_00_0000de30_tmp *) (((u8 *) GT_LOAD_P(LocalView_p3_alclean_00_0000de30_ptr, value->ptr_224)) + (((GenSrem(offset, 10) - (gt_fpu_trunc_w(GT_LOAD_P(LocalView_p3_alclean_00_0000de30_ptr, value->ptr_224)->f32_8) + (-1))) * 0x10)));
        FUN_e465_001d7078(gt_fpu_from_bits(object_ptr->u32_300), gt_fpu_from_bits(object_ptr->u32_304), gt_fpu_from_bits(object_ptr->u32_308), gt_fpu_from_bits(object_ptr->u32_30c), node_ptr, 4);
        offset = GenSrem(offset / 10, 10);
        if (offset == 0)
        {
          item_ptr = (void *) gen_arru32_004de9f0;
        }
        else
        {
          item_ptr = (void *) ((((u8 *) GT_LOAD_P(LocalView_p3_alclean_00_0000de30_ptr, value->ptr_224)) + ((s32) (((offset - (gt_fpu_trunc_w(GT_LOAD_P(LocalView_p3_alclean_00_0000de30_ptr, value->ptr_224)->f32_8) + (-1))) * 0x10)))) + 0x300);
        }
        FUN_e465_001d7078(gt_fpu_from_bits(item_ptr->u32_0), gt_fpu_from_bits(item_ptr->u32_4), gt_fpu_from_bits(item_ptr->u32_8), gt_fpu_from_bits(item_ptr->u32_c), node_ptr, 6);
        GT_LOAD_P(LocalView_p3_alclean_00_NestedView_0000de30_2, value->ptr_178)->u32_e0 = GT_LOAD_P(LocalView_p3_alclean_00_NestedView_0000de30_2, value->ptr_178)->u32_e0 | 0x4000;
      }
    }
  }
  else
  {
    GT_LOAD_P(LocalView_p3_alclean_00_NestedView_0000de30_2, value->ptr_178)->u32_e0 = GT_LOAD_P(LocalView_p3_alclean_00_NestedView_0000de30_2, value->ptr_178)->u32_e0 & 0xffffbfff;
  }
  return;
}
