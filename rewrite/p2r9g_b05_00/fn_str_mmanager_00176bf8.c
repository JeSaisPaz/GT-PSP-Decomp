/* GT PSP EBOOT 0x00176bf8 - leaf helper */
#include "p2r9g_b05_00.h"
void fn_str_mmanager_00176bf8(u32 *object, u32 value2, s32 value3, Arg3Object_22a746 *object4)
{
  Frame_00176bf8 frame;
  LocalView_p2r9g_b05_00_00176bf8_tmp *object_ptr;
  LocalView_p2r9g_b05_00_00176bf8_ptr *item_ptr;
  LocalView_p2r9g_b05_00_00176bf8_tmp2 *node_ptr;
  u32 result;
  (void) value2;
  if (1 < value3)
  {
    FUN_002409b8(frame.slot_30, ((void *) object4) + 4);
    FUN_001c5c34(&frame.slot_34);
    if (frame.slot_34 == 0)
    {
      FUN_00257b7c(gen_str_0049f268);
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00176bf8_ptr, object4->ptr_0);
    }
    else
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00176bf8_ptr, object4->ptr_0);
    }
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049ef84);
      object_ptr = 0;
    }
    else
    {
      (void) object_ptr;
    }
    GT_LOAD_FN(Vcall_00176bf8_1, GT_LOAD_P(Vtable_00176bf8_ptr, item_ptr->ptr_0)->ptr_c)(&frame.slot_38, item_ptr);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00176bf8_tmp2, frame.slot_30[0]);
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00176bf8_tmp2, frame.slot_30[0]);
    if (GT_LOAD_P(LocalView_p2r9g_b05_00_00176bf8_tmp2, frame.slot_30[0]) == 0)
    {
      FUN_00257b7c(gen_str_0049f274);
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00176bf8_tmp2, frame.slot_30[0]);
    }
    result = object_ptr->u32_14;
    if (node_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049f274);
    }
    result = FUN_001c0ba8(frame.slot_34, &frame.slot_38, result, node_ptr->u32_18);
    if ((((void *) (((LocalView_p2r9g_b05_00_00176bf8_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00176bf8_tmp, frame.slot_38) + (-0xc))))) != gen_arru8_00570fd0) && ((object_ptr = (void *) FUN_0035c804(((LocalView_p2r9g_b05_00_00176bf8_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00176bf8_tmp, frame.slot_38) + (-4))), 0xffffffff), ((s32) ((__INTPTR_TYPE__) object_ptr)) < 1)))
    {
      FUN_0038142c(((LocalView_p2r9g_b05_00_00176bf8_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00176bf8_tmp, frame.slot_38) + (-0xc))), frame.slot_40);
    }
    FUN_4202_002579ec(&frame.slot_34);
    FUN_00281b1c(&frame.slot_3c, result);
    if (object != (&frame.slot_3c))
    {
      FUN_00257ad8(object, frame.slot_3c);
    }
    FUN_002579ec(&frame.slot_3c);
    FUN_002579ec(frame.slot_30);
  }
  return;
}
