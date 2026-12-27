/* GT PSP EBOOT 0x0026bd00 - leaf helper */
#include "p2r9g_b09_00.h"
#include "../include/gt_script.h"
void p2r9g_p2r9g_b09_00_0026bd00(Arg0Object_352c4b *value, s32 value2, Arg2Object_7eeea8 *object3)
{
  Frame_0026bd00 frame;
  u8 *cursor;
  LocalView_p2r9g_b09_00_0026bd00_ptr *object_ptr;
  if (GT_SCRIPT_FAIL((u32) value2 >= ((const u32 *) GT_LOAD_P(void, value->voidptr_14))[-3], "writes past the end of a text"))
  {
    return;
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0026bd00_ptr, object3->ptr_0);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ac6b8);
  }
  GT_LOAD_FN(Vcall_0026bd00_1, GT_LOAD_P(Vtable_0026bd00_ptr, object_ptr->ptr_0)->ptr_c)(frame.slot_2c, object_ptr);
  if ((*((s32 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b09_00_NestedView_0026bd00_1, frame.slot_2c[0])) + (-0xc)))) != 0)
  {
    cursor = (void *) GT_LOAD_P(void, value->voidptr_14);
    if ((-1) < (*((s32 *) (cursor + (-4)))))
    {
      FUN_00384ff8(&value->s32_14);
      cursor = (void *) GT_LOAD_P(void, value->voidptr_14);
    }
    if ((-1) < (*((s32 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b09_00_NestedView_0026bd00_1, frame.slot_2c[0])) + (-4)))))
    {
      FUN_00384ff8(frame.slot_2c);
    }
    *(cursor + value2) = GT_LOAD_P(LocalView_p2r9g_b09_00_NestedView_0026bd00_1, frame.slot_2c[0])->u32_0;
  }
  if ((((void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b09_00_NestedView_0026bd00_1, frame.slot_2c[0])) + (-0xc))) != gen_arru8_00570fd0) && ((cursor = (void *) FUN_f2d4_0035c804((LocalView_p2r9g_b09_00_NestedView_0026bd00_1 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b09_00_NestedView_0026bd00_1, frame.slot_2c[0])) + (-4)), 0xffffffff), ((s32) ((__INTPTR_TYPE__) cursor)) < 1)))
  {
    FUN_0038142c((LocalView_p2r9g_b09_00_NestedView_0026bd00_1 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b09_00_NestedView_0026bd00_1, frame.slot_2c[0])) + (-0xc)), frame.slot_30);
  }
  return;
}
