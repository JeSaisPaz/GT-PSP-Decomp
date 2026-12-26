/* GT PSP EBOOT 0x0000b6b0 - leaf helper */
#include "p2r9g_b00_00.h"
void fn_str_point_reset_0000b6b0(Arg0Object_4622c0 *value, Arg1Object_cb9e5a *value2)
{
  LocalView_p2r9g_b00_00_0000b6b0_tmp *object_ptr;
  LocalView_p2r9g_b00_00_0000b6b0_ptr *item_ptr;
  s32 offset;
  u32 result;
  GT_LOAD_P(LocalView_p2r9g_b00_00_NestedView_0000b6b0_1, value->ptr_15c)->u32_e0 = GT_LOAD_P(LocalView_p2r9g_b00_00_NestedView_0000b6b0_1, value->ptr_15c)->u32_e0 | 0x4000;
  GT_LOAD_FN(Vcall_0000b6b0_1, GT_LOAD_P(Vtable_0000b6b0_obj1, ((LocalView_p2r9g_b00_00_0000b6b0_obj1 *) GT_LOAD_P(s32, value->ptr_18c))->ptr_0)->ptr_1a8)(GT_LOAD_P(s32, value->ptr_18c), 1);
  FUN_0020b0cc(GT_LOAD_P(s32, value->ptr_18c), 0, 0.0f);
  GT_LOAD_FN(Vcall_0000b6b0_1, GT_LOAD_P(Vtable_0000b6b0_obj2, ((LocalView_p2r9g_b00_00_0000b6b0_obj2 *) GT_LOAD_P(s32, value->ptr_190))->ptr_0)->ptr_1a8)(GT_LOAD_P(s32, value->ptr_190), 1);
  FUN_0020b0cc(GT_LOAD_P(s32, value->ptr_190), 0, 0.0f);
  result = value->u32_d4;
  FUN_001d75cc(value->u32_d0, value->u32_23c);
  FUN_0ea4_001d75cc(result, value->u32_23c);
  offset = 0;
  object_ptr = (void *) value;
  do
  {
    item_ptr = ((void *) object_ptr) + 0xdc;
    offset = offset + 1;
    object_ptr = ((void *) object_ptr) + 4;
    GT_LOAD_P(Vtable_0000b6b0_ptr, item_ptr->ptr_0)->u32_e0 = GT_LOAD_P(Vtable_0000b6b0_ptr, item_ptr->ptr_0)->u32_e0 & 0xffffbfff;
  }
  while (offset != 10);
  offset = 0;
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000b6b0_ptr, value->ptr_180);
  object_ptr = (void *) value;
  while (1)
  {
    offset = offset + 1;
    GT_LOAD_FN(Vcall_0000b6b0_1, GT_LOAD_P(Vtable_0000b6b0_ptr, item_ptr->ptr_0)->ptr_1a8)(item_ptr, 1);
    FUN_0020b0cc(GT_LOAD_P(s32, object_ptr->ptr_180), 0, 0.0f);
    if (offset == 3)
      break;
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0000b6b0_ptr, object_ptr->ptr_184);
    object_ptr = ((void *) object_ptr) + 4;
  }

  value->u32_26c = value2->u32_8c;
  FUN_002b84c4(0.0f, 1.0f, value->f32_2d4, gen_str_0049476c, 0x7fffffff);
  return;
}
