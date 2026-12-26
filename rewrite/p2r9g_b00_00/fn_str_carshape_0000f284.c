/* GT PSP EBOOT 0x0000f284 - leaf helper */
#include "p2r9g_b00_00.h"
void fn_str_carshape_0000f284(Arg0Object_142a32 *value, s32 value2, void *value3)
{
  Frame_0000f284 frame;
  u32 state;
  LocalView_p2r9g_b00_00_0000f284_ptr *object_ptr;
  GT_PTR32(u8) *aux_ptr;
  LocalView_p2r9g_b00_00_0000f284_ptr3 *item_ptr;
  LocalView_p2r9g_b00_00_0000f284_tmp2 *node_ptr;
  s32 result;
  s32 call_result;
  s32 status;
  u32 out_value;
  LocalView_p2r9g_b00_00_0000f284_tmp7 *record_ptr;
  u8 *temp_ptr;
  LocalView_p2r9g_b00_00_0000f284_fval *owner_ptr;
  u8 *call_ptr;
  u8 *data_ptr;
  u32 word;
  LocalView_p2r9g_b00_00_0000f284_ptr7 *target_ptr;
  void *work_ptr;
  LocalView_p2r9g_b00_00_0000f284_ptr8 *slot_ptr;
  s32 offset;
  LocalView_p2r9g_b00_00_0000f284_ptr9 *entry_ptr;
  LocalView_p2r9g_b00_00_0000f284_ptr10 *context_ptr;
  LocalView_p2r9g_b00_00_0000f284_tmp11 *link_ptr;
  u32 *cursor;
  u32 data_word;
  float value_f;
  float scale_f;
  Vtable_0000f284_tmp4 *handle_ptr;
  Vtable_0000f284_tmp3 *ref_ptr;
  Vtable_0000f284_tmp5 *child_ptr;
  Vtable_0000f284_ptr10 *element_ptr;
  Vtable_0000f284_ptr8 *element_ptr_1;
  s32 delta;
  u8 *value_bytes = (u8 *) value;
  record_ptr = 0;
  item_ptr = (void *) (&value->ptr_24);
  do
  {
    record_ptr = ((void *) record_ptr) + 1;
    item_ptr->u32_0 = 0;
    item_ptr = ((void *) item_ptr) + 4;
  }
  while (record_ptr != ((void *) ((__INTPTR_TYPE__) 0x57)));
  record_ptr = 0;
  item_ptr = (void *) (&value->ptr_180);
  do
  {
    record_ptr = ((void *) record_ptr) + 1;
    item_ptr->u32_0 = 0;
    item_ptr = ((void *) item_ptr) + 4;
  }
  while (record_ptr != ((void *) ((__INTPTR_TYPE__) 0x24)));
  frame.slot_5c = value2;
  GT_STORE_P(frame.slot_58 , (void *) value3);
  record_ptr = (void *) FUN_0008f730(GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_tmp7, value->ptr_4), 0);
  FUN_00165244(&frame.slot_a8, GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr3, frame.slot_58));
  frame.slot_60 = frame.slot_a8;
  FUN_002579ec(&frame.slot_a8);
  value->u32_17c = frame.slot_60;
  FUN_00265b3c(frame.slot_ac, gen_str_004948d0);
  FUN_00165160(&frame.slot_a4);
  FUN_fix50d0ed_00277fd0(frame.slot_60, &frame.slot_a4, frame.slot_ac);
  context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
  FUN_002579ec(&frame.slot_a4);
  GT_STORE_P(value->ptr_164 , (void *) context_ptr);
  FUN_00265d68(frame.slot_ac);
  if (context_ptr != 0)
  {
    FUN_00265b3c(frame.slot_b0, gen_str_004948d8);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_b0);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_104 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_b0);
    work_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr8, value->ptr_104);
    FUN_00265b3c(frame.slot_b4, gen_str_004948e0);
    FUN_00165160(&frame.slot_a4);
    FUN_1c74_00277fd0(work_ptr, &frame.slot_a4, frame.slot_b4);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_24 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_b4);
    FUN_00265b3c(frame.slot_b8, gen_str_004948ec);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_b8);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    FUN_00265d68(frame.slot_b8);
    FUN_00265b3c(frame.slot_bc, gen_str_004948f8);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(slot_ptr, &frame.slot_a4, frame.slot_bc);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    object_ptr->s32_e0 = (object_ptr->s32_e0 & 0xffffbfffU) | (((u32) (record_ptr->s8_13a != '\0')) << 0xe);
    FUN_00265d68(frame.slot_bc);
    FUN_00265b3c(frame.slot_c0, gen_str_00494900);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(slot_ptr, &frame.slot_a4, frame.slot_c0);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    object_ptr->s32_e0 = (object_ptr->s32_e0 & 0xffffbfffU) | (((u32) (record_ptr->s8_13a == '\0')) << 0xe);
    FUN_00265d68(frame.slot_c0);
    FUN_fd98_00265b3c(frame.slot_c4, gen_arrs8_0049490c);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(slot_ptr, &frame.slot_a4, frame.slot_c4);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_28 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_c4);
    FUN_00265b3c(frame.slot_c8, gen_str_00494910);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_c8);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_108 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_c8);
    work_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr8, value->ptr_108);
    FUN_00265b3c(frame.slot_cc, gen_str_0049491c);
    FUN_00165160(&frame.slot_a4);
    FUN_1c74_00277fd0(work_ptr, &frame.slot_a4, frame.slot_cc);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_2c , (void *) slot_ptr);
    FUN_00265d68(frame.slot_cc);
    work_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr8, value->ptr_108);
    FUN_00265b3c(frame.slot_d0, gen_str_0049492c);
    FUN_00165160(&frame.slot_a4);
    FUN_1c74_00277fd0(work_ptr, &frame.slot_a4, frame.slot_d0);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_30 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_d0);
    work_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr8, value->ptr_108);
    FUN_00265b3c(frame.slot_d4, gen_str_00494934);
    FUN_00165160(&frame.slot_a4);
    FUN_1c74_00277fd0(work_ptr, &frame.slot_a4, frame.slot_d4);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_34 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_d4);
    FUN_00265b3c(frame.slot_d8, gen_str_00494948);
    FUN_00265b3c(frame.slot_dc, gen_str_00494954);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_d8);
    if ((GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4) == 0) || ((FUN_00277fd0(GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4), &frame.slot_a4, frame.slot_dc), slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4), GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4) == 0)))
    {
      slot_ptr = 0;
    }
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_38 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_dc);
    FUN_00265d68(frame.slot_d8);
    FUN_00265b3c(frame.slot_e0, gen_str_00494960);
    FUN_00265b3c(frame.slot_e4, gen_str_00494968);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_e0);
    if ((GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4) == 0) || ((FUN_00277fd0(GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4), &frame.slot_a4, frame.slot_e4), slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4), GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4) == 0)))
    {
      slot_ptr = 0;
    }
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_3c , (void *) slot_ptr);
    FUN_00265d68(frame.slot_e4);
    FUN_00265d68(frame.slot_e0);
    FUN_00265b3c(frame.slot_e8, gen_str_00494974);
    FUN_00265b3c(frame.slot_ec, gen_str_0049497c);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_e8);
    if ((GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4) == 0) || ((FUN_00277fd0(GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4), &frame.slot_a4, frame.slot_ec), slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4), GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4) == 0)))
    {
      slot_ptr = 0;
    }
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_40 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_ec);
    FUN_00265d68(frame.slot_e8);
    FUN_00265b3c(frame.slot_f0, gen_str_00494988);
    FUN_00265b3c(frame.slot_f4, gen_str_00494990);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_f0);
    if ((GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4) == 0) || ((FUN_00277fd0(GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4), &frame.slot_a4, frame.slot_f4), slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4), GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4) == 0)))
    {
      slot_ptr = 0;
    }
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_11c , (void *) slot_ptr);
    FUN_00265d68(frame.slot_f4);
    FUN_00265d68(frame.slot_f0);
    FUN_00265b3c(frame.slot_f8, gen_str_00494988);
    FUN_00265b3c(frame.slot_fc, gen_str_004949a0);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_f8);
    if ((GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4) == 0) || ((FUN_00277fd0(GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4), &frame.slot_a4, frame.slot_fc), slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4), GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4) == 0)))
    {
      slot_ptr = 0;
    }
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_120 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_fc);
    FUN_00265d68(frame.slot_f8);
    FUN_00265b3c(frame.slot_100, gen_str_00494988);
    FUN_00265b3c(frame.slot_104, gen_str_004949b0);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_100);
    if ((GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4) == 0) || ((FUN_00277fd0(GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4), &frame.slot_a4, frame.slot_104), slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4), GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4) == 0)))
    {
      slot_ptr = 0;
    }
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_124 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_104);
    FUN_00265d68(frame.slot_100);
    FUN_00265b3c(frame.slot_108, gen_str_004949c0);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_108);
    context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_a4 , (void *) context_ptr);
    FUN_00265d68(frame.slot_108);
    work_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, value->ptr_a4);
    FUN_00265b3c(frame.slot_10c, gen_str_004949c8);
    FUN_00165160(&frame.slot_a4);
    FUN_1c74_00277fd0(work_ptr, &frame.slot_a4, frame.slot_10c);
    context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_a8 , (void *) context_ptr);
    FUN_00265d68(frame.slot_10c);
  }
  FUN_fd98_00265b3c(frame.slot_110, gen_arrs8_004949d4);
  FUN_00165160(&frame.slot_a4);
  FUN_fix50d0ed_00277fd0(frame.slot_60, &frame.slot_a4, frame.slot_110);
  context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
  FUN_002579ec(&frame.slot_a4);
  GT_STORE_P(value->ptr_10c , (void *) ((void *) context_ptr));
  FUN_00265d68(frame.slot_110);
  if (value->s32_10c != 0)
  {
    FUN_00265b3c(frame.slot_114, gen_str_004949dc);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_114);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_44 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_114);
    FUN_00265b3c(frame.slot_118, gen_str_004949ec);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_118);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_48 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_118);
    FUN_00265b3c(frame.slot_11c, gen_str_004949f8);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_11c);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_110 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_11c);
    FUN_00265b3c(frame.slot_120, gen_str_00494a0c);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_120);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_114 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_120);
    FUN_00265b3c(frame.slot_124, gen_str_004949dc);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_124);
    context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_118 , (void *) context_ptr);
    FUN_00265d68(frame.slot_124);
  }
  FUN_00265b3c(frame.slot_128, gen_str_00494a1c);
  FUN_00165160(&frame.slot_a4);
  FUN_fix50d0ed_00277fd0(frame.slot_60, &frame.slot_a4, frame.slot_128);
  context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
  FUN_002579ec(&frame.slot_a4);
  GT_STORE_P(value->ptr_4c , (void *) context_ptr);
  FUN_00265d68(frame.slot_128);
  FUN_00265b3c(frame.slot_12c, gen_str_00494a28);
  FUN_00165160(&frame.slot_a4);
  FUN_fix50d0ed_00277fd0(frame.slot_60, &frame.slot_a4, frame.slot_12c);
  context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
  FUN_002579ec(&frame.slot_a4);
  GT_STORE_P(value->ptr_128 , (void *) context_ptr);
  FUN_00265d68(frame.slot_12c);
  if (context_ptr != 0)
  {
    context_ptr->s32_e0 = context_ptr->s32_e0 | 0x4000;
    FUN_00265b3c(frame.slot_130, gen_str_00494a38);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_130);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_50 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_130);
    FUN_00265b3c(frame.slot_134, gen_str_00494a40);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_134);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_54 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_134);
    FUN_00265b3c(frame.slot_138, gen_str_00494a48);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_138);
    context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_58 , (void *) context_ptr);
    FUN_00265d68(frame.slot_138);
  }
  FUN_00265b3c(frame.slot_13c, gen_str_00494a54);
  FUN_00165160(&frame.slot_a4);
  FUN_fix50d0ed_00277fd0(frame.slot_60, &frame.slot_a4, frame.slot_13c);
  context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
  FUN_002579ec(&frame.slot_a4);
  GT_STORE_P(value->ptr_12c , (void *) context_ptr);
  FUN_00265d68(frame.slot_13c);
  if (context_ptr != 0)
  {
    context_ptr->s32_e0 = context_ptr->s32_e0 | 0x4000;
    FUN_fd98_00265b3c(frame.slot_140, gen_arrs8_00494a60);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_140);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_130 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_140);
    FUN_fd98_00265b3c(frame.slot_144, gen_arrs8_00494a68);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_144);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_140 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_144);
    work_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr8, value->ptr_130);
    FUN_fd98_00265b3c(frame.slot_148, gen_arrs8_00494a60);
    FUN_00165160(&frame.slot_a4);
    FUN_1c74_00277fd0(work_ptr, &frame.slot_a4, frame.slot_148);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_5c , (void *) slot_ptr);
    FUN_00265d68(frame.slot_148);
    work_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr8, value->ptr_140);
    FUN_fd98_00265b3c(frame.slot_14c, gen_arrs8_00494a68);
    FUN_00165160(&frame.slot_a4);
    FUN_1c74_00277fd0(work_ptr, &frame.slot_a4, frame.slot_14c);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_60 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_14c);
    work_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr8, value->ptr_140);
    FUN_00265b3c(frame.slot_150, gen_str_00494a70);
    FUN_00165160(&frame.slot_a4);
    FUN_1c74_00277fd0(work_ptr, &frame.slot_a4, frame.slot_150);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_64 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_150);
    work_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr8, value->ptr_140);
    FUN_00265b3c(frame.slot_154, gen_str_00494a78);
    FUN_00165160(&frame.slot_a4);
    FUN_1c74_00277fd0(work_ptr, &frame.slot_a4, frame.slot_154);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_68 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_154);
    work_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr8, value->ptr_140);
    FUN_00265b3c(frame.slot_158, gen_str_00494a80);
    FUN_00165160(&frame.slot_a4);
    FUN_1c74_00277fd0(work_ptr, &frame.slot_a4, frame.slot_158);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_6c , (void *) slot_ptr);
    FUN_00265d68(frame.slot_158);
    work_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr8, value->ptr_130);
    FUN_00265b3c(frame.slot_15c, gen_str_00494a88);
    FUN_00165160(&frame.slot_a4);
    FUN_1c74_00277fd0(work_ptr, &frame.slot_a4, frame.slot_15c);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_134 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_15c);
    work_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr8, value->ptr_130);
    FUN_00265b3c(frame.slot_160, gen_str_00494a98);
    FUN_00165160(&frame.slot_a4);
    FUN_1c74_00277fd0(work_ptr, &frame.slot_a4, frame.slot_160);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_138 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_160);
    work_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr8, value->ptr_130);
    FUN_00265b3c(frame.slot_164, gen_str_00494aa4);
    FUN_00165160(&frame.slot_a4);
    FUN_1c74_00277fd0(work_ptr, &frame.slot_a4, frame.slot_164);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_13c , (void *) slot_ptr);
    FUN_00265d68(frame.slot_164);
    work_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr8, value->ptr_140);
    FUN_00265b3c(frame.slot_168, gen_str_00494ab4);
    FUN_00165160(&frame.slot_a4);
    FUN_1c74_00277fd0(work_ptr, &frame.slot_a4, frame.slot_168);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_144 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_168);
    work_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr8, value->ptr_140);
    FUN_00265b3c(frame.slot_16c, gen_str_00494ac4);
    FUN_00165160(&frame.slot_a4);
    FUN_1c74_00277fd0(work_ptr, &frame.slot_a4, frame.slot_16c);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_148 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_16c);
    FUN_00265b3c(frame.slot_170, gen_str_00494ad4);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_170);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_178 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_170);
    FUN_00265b3c(frame.slot_174, gen_str_00494adc);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_174);
    context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_88 , (void *) context_ptr);
    FUN_00265d68(frame.slot_174);
  }
  FUN_00265b3c(frame.slot_178, gen_str_00494ae8);
  FUN_00165160(&frame.slot_a4);
  FUN_fix50d0ed_00277fd0(frame.slot_60, &frame.slot_a4, frame.slot_178);
  context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
  FUN_002579ec(&frame.slot_a4);
  GT_STORE_P(value->ptr_168 , (void *) context_ptr);
  FUN_00265d68(frame.slot_178);
  if (context_ptr != 0)
  {
    FUN_fd98_00265b3c(frame.slot_17c, gen_arrs8_00494af4);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_17c);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_16c , (void *) slot_ptr);
    FUN_00265d68(frame.slot_17c);
    FUN_00265b3c(frame.slot_180, gen_str_00494afc);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_180);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_170 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_180);
    FUN_00265b3c(frame.slot_184, gen_str_00494b04);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_184);
    context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_174 , (void *) context_ptr);
    FUN_00265d68(frame.slot_184);
    work_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr8, value->ptr_16c);
    FUN_fd98_00265b3c(frame.slot_188, gen_arrs8_00494b0c);
    FUN_00165160(&frame.slot_a4);
    FUN_1c74_00277fd0(work_ptr, &frame.slot_a4, frame.slot_188);
    context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_70 , (void *) context_ptr);
    FUN_00265d68(frame.slot_188);
    work_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr8, value->ptr_170);
    FUN_fd98_00265b3c(frame.slot_18c, gen_arrs8_00494b0c);
    FUN_00165160(&frame.slot_a4);
    FUN_1c74_00277fd0(work_ptr, &frame.slot_a4, frame.slot_18c);
    context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_74 , (void *) context_ptr);
    FUN_00265d68(frame.slot_18c);
    work_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, value->ptr_174);
    FUN_fd98_00265b3c(frame.slot_190, gen_arrs8_00494b0c);
    FUN_00165160(&frame.slot_a4);
    FUN_1c74_00277fd0(work_ptr, &frame.slot_a4, frame.slot_190);
    context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_78 , (void *) context_ptr);
    FUN_00265d68(frame.slot_190);
    work_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr8, value->ptr_16c);
    FUN_00265b3c(frame.slot_194, gen_str_00494b14);
    FUN_00165160(&frame.slot_a4);
    FUN_1c74_00277fd0(work_ptr, &frame.slot_a4, frame.slot_194);
    context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_7c , (void *) context_ptr);
    FUN_00265d68(frame.slot_194);
    work_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr8, value->ptr_170);
    FUN_00265b3c(frame.slot_198, gen_str_00494b14);
    FUN_00165160(&frame.slot_a4);
    FUN_1c74_00277fd0(work_ptr, &frame.slot_a4, frame.slot_198);
    context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_80 , (void *) context_ptr);
    FUN_00265d68(frame.slot_198);
    work_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, value->ptr_174);
    FUN_00265b3c(frame.slot_19c, gen_str_00494b14);
    FUN_00165160(&frame.slot_a4);
    FUN_1c74_00277fd0(work_ptr, &frame.slot_a4, frame.slot_19c);
    context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_84 , (void *) context_ptr);
    FUN_00265d68(frame.slot_19c);
  }
  FUN_fd98_00265b3c(frame.slot_1a0, gen_arrs8_00494b20);
  FUN_00165160(&frame.slot_a4);
  FUN_fix50d0ed_00277fd0(frame.slot_60, &frame.slot_a4, frame.slot_1a0);
  context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
  FUN_002579ec(&frame.slot_a4);
  GT_STORE_P(value->ptr_150 , (void *) context_ptr);
  FUN_00265d68(frame.slot_1a0);
  work_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, value->ptr_150);
  FUN_00265b3c(frame.slot_1a4, gen_str_00494b24);
  FUN_00165160(&frame.slot_a4);
  FUN_1c74_00277fd0(work_ptr, &frame.slot_a4, frame.slot_1a4);
  context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
  FUN_002579ec(&frame.slot_a4);
  GT_STORE_P(value->ptr_8c , (void *) context_ptr);
  FUN_00265d68(frame.slot_1a4);
  FUN_00265b3c(frame.slot_1a8, gen_str_00494b30);
  FUN_00165160(&frame.slot_a4);
  FUN_fix50d0ed_00277fd0(frame.slot_60, &frame.slot_a4, frame.slot_1a8);
  context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
  FUN_002579ec(&frame.slot_a4);
  GT_STORE_P(value->ptr_154 , (void *) context_ptr);
  FUN_00265d68(frame.slot_1a8);
  work_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, value->ptr_154);
  FUN_00265b3c(frame.slot_1ac, gen_str_00494b38);
  FUN_00165160(&frame.slot_a4);
  FUN_1c74_00277fd0(work_ptr, &frame.slot_a4, frame.slot_1ac);
  context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
  FUN_002579ec(&frame.slot_a4);
  GT_STORE_P(value->ptr_90 , (void *) context_ptr);
  FUN_00265d68(frame.slot_1ac);
  FUN_00265b3c(frame.slot_1b0, gen_str_00494b48);
  FUN_00165160(&frame.slot_a4);
  FUN_fix50d0ed_00277fd0(frame.slot_60, &frame.slot_a4, frame.slot_1b0);
  context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
  FUN_002579ec(&frame.slot_a4);
  GT_STORE_P(value->ptr_14c , (void *) context_ptr);
  FUN_00265d68(frame.slot_1b0);
  work_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, value->ptr_14c);
  FUN_00265b3c(frame.slot_1b4, gen_str_00494b54);
  FUN_00165160(&frame.slot_a4);
  FUN_1c74_00277fd0(work_ptr, &frame.slot_a4, frame.slot_1b4);
  context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
  FUN_002579ec(&frame.slot_a4);
  GT_STORE_P(value->ptr_94 , (void *) context_ptr);
  FUN_00265d68(frame.slot_1b4);
  FUN_00265b3c(frame.slot_1b8, gen_str_00494b60);
  FUN_00165160(&frame.slot_a4);
  FUN_fix50d0ed_00277fd0(frame.slot_60, &frame.slot_a4, frame.slot_1b8);
  context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
  FUN_002579ec(&frame.slot_a4);
  GT_STORE_P(value->ptr_158 , (void *) context_ptr);
  FUN_00265d68(frame.slot_1b8);
  if (context_ptr != 0)
  {
    FUN_00265b3c(frame.slot_1bc, gen_str_00494b60);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_1bc);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_98 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_1bc);
    FUN_00265b3c(frame.slot_1c0, gen_str_00494b6c);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_1c0);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_9c , (void *) slot_ptr);
    FUN_00265d68(frame.slot_1c0);
    FUN_00265b3c(frame.slot_1c4, gen_str_00494b78);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_1c4);
    context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_a0 , (void *) context_ptr);
    FUN_00265d68(frame.slot_1c4);
  }
  FUN_00265b3c(frame.slot_1c8, gen_str_00494b80);
  FUN_00165160(&frame.slot_a4);
  FUN_fix50d0ed_00277fd0(frame.slot_60, &frame.slot_a4, frame.slot_1c8);
  context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
  FUN_002579ec(&frame.slot_a4);
  GT_STORE_P(value->ptr_ac , (void *) context_ptr);
  FUN_00265d68(frame.slot_1c8);
  if (context_ptr != 0)
  {
    FUN_00265b3c(frame.slot_1cc, gen_str_00494b80);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_1cc);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_b0 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_1cc);
    FUN_00265b3c(frame.slot_1d0, gen_str_00494b8c);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_1d0);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_b4 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_1d0);
    FUN_00265b3c(frame.slot_1d4, gen_str_00494b98);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_1d4);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_b8 , (void *) slot_ptr);
    FUN_00265d68(frame.slot_1d4);
    FUN_00265b3c(frame.slot_1d8, gen_str_00494ba4);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_1d8);
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_bc , (void *) slot_ptr);
    FUN_00265d68(frame.slot_1d8);
    FUN_00265b3c(frame.slot_1dc, gen_str_00494bb0);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(context_ptr, &frame.slot_a4, frame.slot_1dc);
    context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_c0 , (void *) context_ptr);
    FUN_00265d68(frame.slot_1dc);
  }
  FUN_00265b3c(frame.slot_1e0, gen_str_00494bbc);
  FUN_00165160(&frame.slot_a4);
  FUN_fix50d0ed_00277fd0(frame.slot_60, &frame.slot_a4, frame.slot_1e0);
  GT_STORE_P(frame.slot_70 , (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4));
  FUN_002579ec(&frame.slot_a4);
  FUN_00265d68(frame.slot_1e0);
  if (GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_tmp7, frame.slot_70) != 0)
  {
    GT_STORE_P(value->ptr_15c , (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_tmp7, frame.slot_70));
    FUN_00265b3c(frame.slot_1e4, gen_str_00494bc8);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_tmp7, frame.slot_70), &frame.slot_a4, frame.slot_1e4);
    context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_d0 , (void *) context_ptr);
    FUN_00265d68(frame.slot_1e4);
    FUN_00265b3c(frame.slot_1e8, gen_str_00494bd0);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_tmp7, frame.slot_70), &frame.slot_a4, frame.slot_1e8);
    context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_d4 , (void *) context_ptr);
    FUN_00265d68(frame.slot_1e8);
    record_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, value->ptr_d4)->voidptr_90);
    GT_STORE_P(value->ptr_180 , (void *) record_ptr);
    record_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_54);
    GT_STORE_P(value->ptr_184 , (void *) record_ptr);
    value->u32_188 = record_ptr->u32_54;
    FUN_00265b3c(frame.slot_1ec, gen_str_00494bdc);
    FUN_00165160(&frame.slot_a4);
    FUN_00277fd0(GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_tmp7, frame.slot_70), &frame.slot_a4, frame.slot_1ec);
    context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    GT_STORE_P(value->ptr_d8 , (void *) context_ptr);
    FUN_00265d68(frame.slot_1ec);
    GT_STORE_P(frame.slot_68 , (void *) frame.slot_9c);
    record_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_tmp7, frame.slot_70))[0x24]);
    GT_STORE_P(value->ptr_18c , (void *) record_ptr);
    value->u32_190 = record_ptr->u32_54;
    aux_ptr = (void *) gen_tbl_00483d68;
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr3, frame.slot_68);
    do
    {
      entry_ptr = (void *) item_ptr;
      target_ptr = (void *) aux_ptr;
      temp_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_4);
      call_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_8);
      data_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_c);
      GT_STORE_P(entry_ptr->ptr_0 , (void *) GT_LOAD_P(void, target_ptr->voidptr_0));
      GT_STORE_P(entry_ptr->ptr_4 , (void *) ((void *) temp_ptr));
      GT_STORE_P(entry_ptr->ptr_8 , (void *) call_ptr);
      GT_STORE_P(entry_ptr->ptr_c , (void *) data_ptr);
      temp_ptr = GT_LOAD_P(void, gen_ptr_00483d88);
      aux_ptr = (void *) (((u8 *) target_ptr) + 16);
      item_ptr = (LocalView_p2r9g_b00_00_0000f284_ptr3 *) (((u8 *) entry_ptr) + 16);
    }
    while (((void *) (((u8 *) target_ptr) + 16)) != gen_tbl_00483d88);
    GT_STORE_P(entry_ptr->ptr_14 , (void *) GT_LOAD_P(void, target_ptr->voidptr_14));
    item_ptr = (void *) (value_bytes + 0xdc);
    frame.slot_6c = 5;
    context_ptr = (void *) (value_bytes + 0x19c);
    GT_STORE_P(entry_ptr->ptr_10 , (void *) temp_ptr);
    do
    {
      frame.slot_6c = frame.slot_6c + 3;
      FUN_00265b3c(frame.slot_1f0, GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr3, frame.slot_68)->voidptr_0));
      FUN_00165160(&frame.slot_a4);
      FUN_00277fd0(GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_tmp7, frame.slot_70), &frame.slot_a4, frame.slot_1f0);
      slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
      FUN_002579ec(&frame.slot_a4);
      GT_STORE_P(item_ptr->ptr_0 , (void *) ((void *) slot_ptr));
      item_ptr = (LocalView_p2r9g_b00_00_0000f284_ptr3 *) (((u8 *) item_ptr) + 4);
      GT_STORE_P(frame.slot_68 , (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr3, frame.slot_68)) + 4));
      FUN_00265d68(frame.slot_1f0);
      if (slot_ptr == 0)
        break;
      FUN_00265b3c(frame.slot_1f4, gen_str_00494be8);
      FUN_00165160(&frame.slot_a4);
      FUN_00277fd0(slot_ptr, &frame.slot_a4, frame.slot_1f4);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
      FUN_002579ec(&frame.slot_a4);
      FUN_00265d68(frame.slot_1f4);
      FUN_00265b3c(frame.slot_1f8, gen_str_00494bf4);
      FUN_00165160(&frame.slot_a4);
      FUN_00277fd0(slot_ptr, &frame.slot_a4, frame.slot_1f8);
      slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
      FUN_002579ec(&frame.slot_a4);
      FUN_00265d68(frame.slot_1f8);
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_tmp7, object_ptr->ptr_90);
      GT_STORE_P(((GT_PTR32(void) *) context_ptr)[-2], (void *) ((void *) record_ptr));
      ((u32 *) context_ptr)[-1] = record_ptr->s32_54;
      GT_STORE_P(context_ptr->ptr_0 , (void *) ((Vtable_0000f284_ptr10 *) GT_LOAD_P(void, slot_ptr->voidptr_90)));
      context_ptr = (LocalView_p2r9g_b00_00_0000f284_ptr10 *) (((u8 *) context_ptr) + 12);
    }
    while (frame.slot_6c != 0x23);
  }
  record_ptr = (LocalView_p2r9g_b00_00_0000f284_tmp7 *) ((__INTPTR_TYPE__) 0x23);
  item_ptr = (void *) (value_bytes + 0xb0);
  work_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
  while (1)
  {
    FUN_fd98_00265b3c(frame.slot_1fc, gen_arrs8_00494c00);
    FUN_00165160(&frame.slot_a4);
    FUN_1c74_00277fd0(work_ptr, &frame.slot_a4, frame.slot_1fc);
    context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
    FUN_002579ec(&frame.slot_a4);
    FUN_00265d68(frame.slot_1fc);
    record_ptr = (LocalView_p2r9g_b00_00_0000f284_tmp7 *) (((u8 *) record_ptr) + 1);
    item_ptr = (LocalView_p2r9g_b00_00_0000f284_ptr3 *) (((u8 *) item_ptr) + 4);
    FUN_0020b114(GT_LOAD_P(s32, context_ptr->ptr_90), 0, 0.0f);
    if (record_ptr == ((void *) ((__INTPTR_TYPE__) 0x27)))
      break;
    work_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
  }

  FUN_00265b3c(frame.slot_200, gen_str_00494c08);
  FUN_00165160(&frame.slot_a4);
  FUN_fix50d0ed_00277fd0(frame.slot_60, &frame.slot_a4, frame.slot_200);
  context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
  FUN_002579ec(&frame.slot_a4);
  GT_STORE_P(value->ptr_160 , (void *) context_ptr);
  FUN_00265d68(frame.slot_200);
  context_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr3, frame.slot_58)->voidptr_4);
  item_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr3, frame.slot_58)) + 4);
  if (context_ptr == 0)
  {
    FUN_00257b7c(gen_str_004946dc);
  }
  record_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0000f284_4, GT_LOAD_P(Vtable_0000f284_ptr10, context_ptr->ptr_0)->ptr_7c)(context_ptr));
  or_reserve_2_003854e4(((Arg0Object_142a32 *) ((void *) value + 0x230)), record_ptr);
  FUN_00385338(((Arg0Object_142a32 *) ((void *) value + 0x230)), GT_LOAD_P(void, value->voidptr_230), GT_LOAD_P(u32, value->ptr_234));
  if (record_ptr != 0)
  {
    value_f = 1.0f;
    scale_f = 1.0f;
    offset = 0;
    link_ptr = 0;
    context_ptr = (void *) (((Arg0Object_142a32 *) ((void *) value + 0x210)));
    do
    {
      slot_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
      if (slot_ptr == 0)
      {
        FUN_00257b7c(gen_str_004946dc);
        node_ptr = 0;
      }
      element_ptr_1 = GT_LOAD_P(void, ((GT_PTR32(void) *) slot_ptr)[0]);
      GT_LOAD_FN(Vcall_0000f284_1, element_ptr_1->ptr_84)(&frame.slot_a4, slot_ptr, offset);
      slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
      if (GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4) == 0)
      {
        FUN_00257b7c(gen_str_004946dc);
        node_ptr = 0;
      }
      element_ptr_1 = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4))[0]);
      GT_LOAD_FN(Vcall_0000f284_1, element_ptr_1->ptr_84)(&frame.slot_204, slot_ptr, 0);
      slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr8, frame.slot_204);
      if (GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr8, frame.slot_204) == 0)
      {
        FUN_00257b7c(gen_str_004946dc);
        node_ptr = 0;
      }
      element_ptr_1 = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr8, frame.slot_204))[0]);
      node_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0000f284_4, element_ptr_1->ptr_3c)(slot_ptr));
      FUN_002579ec(&frame.slot_204);
      slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
      if (GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4) == 0)
      {
        FUN_00257b7c(gen_str_004946dc);
      }
      ref_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4)))[0]);
      GT_LOAD_FN(Vcall_0000f284_1, ref_ptr->ptr_84)(&frame.slot_208, slot_ptr, 1);
      slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr8, frame.slot_208);
      if (GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr8, frame.slot_208) == 0)
      {
        FUN_00257b7c(gen_str_004946dc);
      }
      ref_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr8, frame.slot_208)))[0]);
      result = GT_LOAD_FN(Vcall_0000f284_2, ref_ptr->ptr_3c)(slot_ptr);
      FUN_002579ec(&frame.slot_208);
      slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
      if (GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4) == 0)
      {
        FUN_00257b7c(gen_str_004946dc);
      }
      handle_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4)))[0]);
      GT_LOAD_FN(Vcall_0000f284_1, handle_ptr->ptr_84)(&frame.slot_20c, slot_ptr, 2);
      slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr8, frame.slot_20c);
      if (GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr8, frame.slot_20c) == 0)
      {
        FUN_00257b7c(gen_str_004946dc);
      }
      handle_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr8, frame.slot_20c)))[0]);
      call_result = GT_LOAD_FN(Vcall_0000f284_2, handle_ptr->ptr_3c)(slot_ptr);
      FUN_002579ec(&frame.slot_20c);
      slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
      if (GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4) == 0)
      {
        FUN_00257b7c(gen_str_004946dc);
      }
      child_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4)))[0]);
      GT_LOAD_FN(Vcall_0000f284_1, child_ptr->ptr_84)(&frame.slot_210, slot_ptr, 3);
      slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr8, frame.slot_210);
      if (GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr8, frame.slot_210) == 0)
      {
        FUN_00257b7c(gen_str_004946dc);
      }
      child_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr8, frame.slot_210)))[0]);
      status = GT_LOAD_FN(Vcall_0000f284_2, child_ptr->ptr_3c)(slot_ptr);
      FUN_002579ec(&frame.slot_210);
      if (status < 0)
      {
        scale_f = (float) ((__INTPTR_TYPE__) node_ptr);
        value_f = gt_fpu_cvt_s_w(result);
        owner_ptr = (LocalView_p2r9g_b00_00_0000f284_fval *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, value->voidptr_230)) + (u32) (__UINTPTR_TYPE__) link_ptr)));
        owner_ptr->f32_c = 0.0f;
        owner_ptr->f32_8 = gt_fpu_cvt_s_w(call_result);
        owner_ptr->f32_0 = scale_f;
        owner_ptr->f32_4 = value_f;
        GT_STORE_P(context_ptr->ptr_0 , (LocalView_p2r9g_b00_00_0000f284_tmp11 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, value->voidptr_230)) + (u32) (__UINTPTR_TYPE__) link_ptr))));
        context_ptr = ((void *) context_ptr) + 4;
      }
      else
      {
        owner_ptr = (LocalView_p2r9g_b00_00_0000f284_fval *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) link_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, value->voidptr_230)))));
        owner_ptr->f32_0 = GenDivF((float) ((__INTPTR_TYPE__) node_ptr), scale_f);
        owner_ptr->f32_c = GenDivF(gt_fpu_cvt_s_w(status), value_f);
        owner_ptr->f32_4 = GenDivF(gt_fpu_cvt_s_w(result), value_f);
        owner_ptr->f32_8 = GenDivF(gt_fpu_cvt_s_w(call_result), scale_f);
      }
      offset = offset + 1;
      FUN_002579ec(&frame.slot_a4);
      link_ptr = ((void *) link_ptr) + 0x10;
    }
    while (((u32) ((__UINTPTR_TYPE__) record_ptr)) != ((u32) offset));
  }
  context_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr3, frame.slot_58)->voidptr_8);
  GT_STORE_P(frame.slot_64 , (void *) (((LocalView_p2r9g_b00_00_0000f284_ptr3 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr3, frame.slot_58) + 8))));
  if (context_ptr == 0)
  {
    FUN_00257b7c(gen_str_004946dc);
  }
  record_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0000f284_4, GT_LOAD_P(Vtable_0000f284_ptr10, context_ptr->ptr_0)->ptr_7c)(context_ptr));
  or_reserve_003853e8(((Arg0Object_142a32 *) ((void *) value + 0x23c)), record_ptr);
  FUN_003855e0(((Arg0Object_142a32 *) ((void *) value + 0x23c)), value->u32_23c, value->u32_240);
  if (record_ptr != 0)
  {
    offset = 0;
    do
    {
      context_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_64)->voidptr_0);
      if (context_ptr == 0)
      {
        FUN_00257b7c(gen_str_004946dc);
      }
      /* lw v1,(node): the call reads the object's own vtable */
      element_ptr = GT_LOAD_P(Vtable_0000f284_ptr10, context_ptr->ptr_0);
      delta = offset * 0x20;
      GT_LOAD_FN(Vcall_0000f284_5, element_ptr->ptr_84)(&frame.slot_a4, context_ptr, offset);
      context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
      owner_ptr = (void *) (delta + GT_LOAD_P(void, value->voidptr_23c));
      if (GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4) == 0)
      {
        FUN_00257b7c(gen_str_004946dc);
      }
      GT_LOAD_FN(Vcall_0000f284_5, GT_LOAD_P(Vtable_0000f284_ptr10, context_ptr->ptr_0)->ptr_84)(&frame.slot_214, context_ptr, 0);
      context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_214);
      if (GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_214) == 0)
      {
        FUN_00257b7c(gen_str_004946dc);
        link_ptr = 0;
      }
      else
      {
        (void) element_ptr;
      }
      value_f = (float) GT_LOAD_FN(Vcall_0000f284_3, GT_LOAD_P(Vtable_0000f284_ptr10, *((GT_PTR32(void) *) (void *) (context_ptr)))->ptr_54)(context_ptr);
      owner_ptr->f32_10 = GenBitsF32(0xffffffffu);
      owner_ptr->f32_0 = GenDivF(value_f, 255.0f);
      FUN_002579ec(&frame.slot_214);
      context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
      link_ptr = (void *) (delta + GT_LOAD_P(void, value->voidptr_23c));
      if (GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4) == 0)
      {
        FUN_00257b7c(gen_str_004946dc);
      }
      GT_LOAD_FN(Vcall_0000f284_5, GT_LOAD_P(Vtable_0000f284_ptr10, context_ptr->ptr_0)->ptr_84)(&frame.slot_218, context_ptr, 1);
      context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_218);
      if (GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_218) == 0)
      {
        FUN_00257b7c(gen_str_004946dc);
      }
      ref_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_218)))[0]);
      value_f = (float) GT_LOAD_FN(Vcall_0000f284_3, ref_ptr->ptr_54)(context_ptr);
      link_ptr->u32_10 = 0xffffffff;
      link_ptr->f32_4 = GenDivF(value_f, 255.0f);
      FUN_002579ec(&frame.slot_218);
      context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
      link_ptr = (void *) (delta + GT_LOAD_P(void, value->voidptr_23c));
      if (GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4) == 0)
      {
        FUN_00257b7c(gen_str_004946dc);
      }
      GT_LOAD_FN(Vcall_0000f284_5, GT_LOAD_P(Vtable_0000f284_ptr10, context_ptr->ptr_0)->ptr_84)(&frame.slot_21c, context_ptr, 2);
      context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_21c);
      if (GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_21c) == 0)
      {
        FUN_00257b7c(gen_str_004946dc);
      }
      ref_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_21c)))[0]);
      value_f = (float) GT_LOAD_FN(Vcall_0000f284_3, ref_ptr->ptr_54)(context_ptr);
      link_ptr->u32_10 = 0xffffffff;
      link_ptr->f32_8 = GenDivF(value_f, 255.0f);
      FUN_002579ec(&frame.slot_21c);
      context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4);
      node_ptr = (void *) (delta + GT_LOAD_P(void, value->voidptr_23c));
      if (GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_a4) == 0)
      {
        FUN_00257b7c(gen_str_004946dc);
      }
      GT_LOAD_FN(Vcall_0000f284_5, GT_LOAD_P(Vtable_0000f284_ptr10, context_ptr->ptr_0)->ptr_84)(&frame.slot_220, context_ptr, 3);
      context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_220);
      if (GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_220) == 0)
      {
        FUN_00257b7c(gen_str_004946dc);
        link_ptr = 0;
      }
      else
      {
        (void) element_ptr;
      }
      offset = offset + 1;
      value_f = (float) GT_LOAD_FN(Vcall_0000f284_3, GT_LOAD_P(Vtable_0000f284_ptr10, context_ptr->ptr_0)->ptr_54)(context_ptr);
      node_ptr->u32_10 = 0xffffffff;
      node_ptr->f32_c = GenDivF(value_f, 255.0f);
      FUN_002579ec(&frame.slot_220);
      FUN_002579ec(&frame.slot_a4);
    }
    while (((u32) ((__UINTPTR_TYPE__) record_ptr)) != ((u32) offset));
  }
  context_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr3, frame.slot_58)->voidptr_c);
  if (context_ptr == 0)
  {
    FUN_00257b7c(gen_str_004946dc);
    record_ptr = 0;
  }
  else
  {
    record_ptr = (void *) GT_LOAD_P(Vtable_0000f284_ptr10, context_ptr->ptr_0);
  }
  GT_LOAD_FN(Vcall_0000f284_6, GT_LOAD_P(Vtable_0000f284_ptr10, context_ptr->ptr_0)->ptr_c)(&frame.slot_224, context_ptr);
  FUN_00009e48(value, GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_tmp7, frame.slot_224));
  if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_tmp7, frame.slot_224), gen_arru8_00570fd0))
  {
    FUN_0038142c(((LocalView_p2r9g_b00_00_0000f284_tmp7 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_tmp7, frame.slot_224) + (-0xc))), frame.slot_230);
  }
  if (4 < frame.slot_5c)
  {
    data_word = 1;
    work_ptr = (void *) fn_str_gameregioncode_002b9c28();
    record_ptr = (void *) FUN_00331fd8(work_ptr, gen_arru8_00494c18);
    if (record_ptr == 0)
    {
      data_word = 100;
    }
    record_ptr = 0;
    item_ptr = ((LocalView_p2r9g_b00_00_0000f284_ptr3 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr3, frame.slot_58) + 0x10));
    cursor = (void *) (((Arg0Object_142a32 *) ((void *) value + 0x280)));
    do
    {
      context_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
      if (context_ptr == 0)
      {
        FUN_00257b7c(gen_str_004946dc);
      }
      GT_LOAD_FN(Vcall_0000f284_5, GT_LOAD_P(Vtable_0000f284_ptr10, context_ptr->ptr_0)->ptr_84)(&frame.slot_228, context_ptr, record_ptr);
      context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_228);
      if (GT_LOAD_P(LocalView_p2r9g_b00_00_0000f284_ptr10, frame.slot_228) == 0)
      {
        FUN_00257b7c(gen_str_004946dc);
      }
      out_value = GT_LOAD_FN(Vcall_0000f284_4, GT_LOAD_P(Vtable_0000f284_ptr10, context_ptr->ptr_0)->ptr_4c)(context_ptr);
      FUN_002579ec(&frame.slot_228);
      state = (u32) (((u64) out_value) * ((u64) data_word));
      word = 99999999;
      if ((((s32) ((((u64) out_value) * ((u64) data_word)) >> 0x20)) == 0) && ((word = state, 0x5f5e0fe < state)))
      {
        word = 99999999;
      }
      record_ptr = ((void *) record_ptr) + 1;
      *cursor = word;
      cursor = cursor + 1;
    }
    while (record_ptr != ((void *) ((__INTPTR_TYPE__) 4)));
  }
  value->u8_c = 0xff;
  record_ptr = 0;
  value->u32_27c = 0xffffffff;
  value->u8_b = 0xff;
  entry_ptr = (void *) (((Arg0Object_142a32 *) ((void *) value + 0x2a8)));
  item_ptr = (void *) (((Arg0Object_142a32 *) ((void *) value + 0xb0)));
  value->u8_a = 0xff;
  value->u8_d = 0xff;
  value->u32_294 = 0;
  value->u32_20 = 0;
  value->u8_e = 0;
  do
  {
    item_ptr->u32_1e8 = 0x481907ff;
    frame.slot_a0 = (float) (((u32) ((__UINTPTR_TYPE__) record_ptr)) << 4);
    record_ptr = ((void *) record_ptr) + 1;
    FUN_001669c4(item_ptr->u32_0, 0, &frame.slot_a0, 0, 0);
    entry_ptr->u32_0 = 0;
    item_ptr = ((void *) item_ptr) + 4;
    entry_ptr->u32_4 = 0;
    entry_ptr = ((void *) entry_ptr) + 8;
  }
  while (record_ptr != ((void *) ((__INTPTR_TYPE__) 4)));
  FUN_00265b3c(frame.slot_22c, gen_str_00494c1c);
  FUN_fix50d0ed_00277fd0(frame.slot_60, ((Arg0Object_142a32 *) ((void *) value + 0x2d8)), frame.slot_22c);
  FUN_00265d68(frame.slot_22c);
  value->u8_8 = 1;
  return;
}
