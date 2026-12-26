/* GT PSP EBOOT 0x003903a0 - leaf helper */
#include "p2r9g_b14_00.h"
void p2r9g_p2r9g_b14_00_003903a0(Arg0Object_ca2731 *object, s32 value2, s32 value3, s32 value4)
{
  Frame_003903a0 frame;
  LocalView_p2r9g_b14_00_003903a0_tmp *object_ptr;
  u8 *aux_ptr;
  void *cursor;
  u8 *temp_ptr;
  u32 offset;
  u8 *scan_ptr;
  s32 state;
  cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_NestedView_003903a0_1, object->ptr_0);
  offset = ((*((s32 *) (((u8 *) cursor) + (-0xc)))) + value4) - value3;
  state = ((*((s32 *) (((u8 *) cursor) + (-0xc)))) - value2) - value3;
  if (((*((u32 *) (((u8 *) cursor) + (-8)))) < offset) || (0 < (*((s32 *) (((u8 *) cursor) + (-4))))))
  {
    object_ptr = (void *) fn_str_basic_string_s_create_948d_0038fb20(offset, *((u32 *) (((u8 *) cursor) + (-8))), frame.slot_30);
    cursor = &object_ptr->u8_c;
    if (value2 != 0)
    {
      if (value2 == 1)
      {
        object_ptr->u8_c = GT_LOAD_P(LocalView_p2r9g_b14_00_NestedView_003903a0_1, object->ptr_0)->u8_0;
      }
      else
      {
        FUN_8369_00375a88(cursor, GT_LOAD_P(LocalView_p2r9g_b14_00_NestedView_003903a0_1, object->ptr_0), value2);
      }
    }
    if (state == 0)
    {
      scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_NestedView_003903a0_1, object->ptr_0);
    }
    else
    {
      aux_ptr = (((u8 *) cursor) + value2) + value4;
      temp_ptr = (((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_00_NestedView_003903a0_1, object->ptr_0)) + value2) + value3;
      if (state == 1)
      {
        *aux_ptr = *temp_ptr;
      }
      else
      {
        FUN_00375a88(aux_ptr, temp_ptr, (void *) ((__INTPTR_TYPE__) state));
      }
      scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_NestedView_003903a0_1, object->ptr_0);
    }
    if (((scan_ptr + (-0xc)) != gen_arru8_00571298) && ((object_ptr = (void *) FUN_f2d4_0035c804(scan_ptr + (-4), 0xffffffff), ((s32) ((__INTPTR_TYPE__) object_ptr)) < 1)))
    {
      thunk_FUN_182d_00331254(scan_ptr + (-0xc), frame.slot_30);
    }
    GT_STORE_P(object->ptr_0 , (void *) cursor);
    label_1:
    aux_ptr = ((u8 *) cursor) + (s32) offset;

  }
  else
  {
    aux_ptr = ((u8 *) cursor) + (s32) offset;
    if (state != 0)
    {
      if (value4 == value3)
      {
        *((u32 *) (((u8 *) cursor) + (-4))) = 0;
        goto label_2;
      }
      temp_ptr = (cursor + value2) + value3;
      aux_ptr = (cursor + value2) + value4;
      if (state == 1)
      {
        *aux_ptr = *temp_ptr;
        cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_NestedView_003903a0_1, object->ptr_0);
      }
      else
      {
        FUN_00375bac(aux_ptr, temp_ptr, (void *) ((__INTPTR_TYPE__) state));
        cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_NestedView_003903a0_1, object->ptr_0);
      }
      goto label_1;
    }
  }
  *((u32 *) (cursor + (-4))) = 0;
  label_2:
  *((u32 *) (cursor + (-0xc))) = offset;

  *aux_ptr = 0;
  return;
}
