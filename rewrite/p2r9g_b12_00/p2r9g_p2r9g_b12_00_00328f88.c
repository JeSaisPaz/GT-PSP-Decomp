/* GT PSP EBOOT 0x00328f88 - leaf helper */
#include "p2r9g_b12_00.h"
void *p2r9g_p2r9g_b12_00_00328f88(Arg0Object_008b19 *value, void *value2, s32 value3, u32 value4)
{
  void *aux_ptr;
  void *temp_ptr;
  LocalView_p2r9g_b12_00_00328f88_tmp3 *object_ptr;
  LocalView_p2r9g_b12_00_00328f88_tmp5 *item_ptr;
  LocalView_p2r9g_b12_00_00328f88_tmp5 *node_ptr;
  void *call_ptr;
  void *data_ptr;
  u8 *value2_bytes = (u8 *) value2;
  if (value2 == 0)
  {
    aux_ptr = (void *) FUN_00328b18(value, value3, value4);
    return aux_ptr;
  }
  call_ptr = value2_bytes + (-0x10);
  aux_ptr = (void *) FUN_00328780(value, call_ptr);
  object_ptr = 0;
  if (aux_ptr != 0)
  {
    FUN_00330d40(((void *) value) + 0x58);
    node_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (value2_bytes + (-0xc))));
    item_ptr = (LocalView_p2r9g_b12_00_00328f88_tmp5 *) ((__INTPTR_TYPE__) ((value3 + 0xfU) & 0xfffffff0));
    data_ptr = ((void *) item_ptr) + 0x10;
    aux_ptr = value2;
    if (((void *) ((__INTPTR_TYPE__) (((u8 *) node_ptr) - ((u8 *) call_ptr)))) < ((void *) ((u8 *) data_ptr)))
    {
      if (((void *) node_ptr) < GT_LOAD_P(void, value->voidptr_8))
      {
        if (node_ptr->s32_8 == (-1))
        {
          aux_ptr = 0;
        }
        else
        {
          FUN_6c6e_00328720(value, node_ptr);
          FUN_00328484(value, call_ptr, node_ptr);
          node_ptr = (LocalView_p2r9g_b12_00_00328f88_tmp5 *) ((__INTPTR_TYPE__) (((u8 *) (GT_LOAD_P(void, *((GT_PTR32(void) *) (value2_bytes + (-0xc)))))) - ((u8 *) call_ptr)));
          if (((void *) node_ptr) < data_ptr)
          {
            aux_ptr = 0;
          }
          else
            if ((((void *) item_ptr) + 0x30) <= ((void *) node_ptr))
          {
            temp_ptr = (void *) FUN_6b0e_0032842c(value, call_ptr, data_ptr);
            FUN_00328504(value, temp_ptr);
          }
        }
      }
      else
      {
        aux_ptr = 0;
      }
    }
    else
      if (((void *) ((u8 *) (((void *) item_ptr) + 0x30))) <= ((void *) ((__INTPTR_TYPE__) (((u8 *) node_ptr) - ((u8 *) call_ptr)))))
    {
      object_ptr = (void *) FUN_6b0e_0032842c(value, call_ptr, data_ptr);
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00328f88_tmp5, object_ptr->ptr_4);
      if ((((void *) item_ptr) < GT_LOAD_P(void, value->voidptr_8)) && (item_ptr->s32_8 != (-1)))
      {
        FUN_6c6e_00328720(value, item_ptr);
        FUN_00328484(value, object_ptr, item_ptr);
      }
      FUN_00328504(value, object_ptr);
    }
    FUN_1eba_00330d80(((void *) value) + 0x58);
    if (aux_ptr != 0)
    {
      return aux_ptr;
    }
    object_ptr = (void *) FUN_a51b_00328b18(value, data_ptr, value4);
    if (object_ptr != 0)
    {
      FUN_e4c3_00375a88(object_ptr, value2, (void *) ((__INTPTR_TYPE__) ((((u8 *) (GT_LOAD_P(void, *((GT_PTR32(void) *) (value2_bytes + (-0xc)))))) - ((u8 *) call_ptr)) + (-0x10))));
    }
    FUN_00328e7c(value, value2);
  }
  return object_ptr;
}
