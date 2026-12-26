/* GT PSP EBOOT 0x00327b74 - leaf helper */
#include "p2r7_b12_00.h"
void p2r7_p2r7_b12_00_00327b74(Arg0Object_2ebd86 *value)
{
  s32 word;
  u32 *aux_ptr;
  LocalView_p2r7_b12_00_00327b74_ptr2 *object_ptr;
  u32 *temp_ptr;
  LocalView_p2r7_b12_00_00327b74_tmp2 *item_ptr;
  LocalView_p2r7_b12_00_00327b74_tmp3 *node_ptr;
  LocalView_p2r7_b12_00_00327b74_ptr4 *record_ptr;
  record_ptr = 0;
  FUN_00327b10(value);
  word = value->s32_48;
  item_ptr = GT_LOAD_P(LocalView_p2r7_b12_00_00327b74_tmp2, value->ptr_44);
  object_ptr = GT_LOAD_P(LocalView_p2r7_b12_00_00327b74_ptr2, value->ptr_2c);
  value->u32_38 = 0;
  aux_ptr = GT_LOAD_P(void, item_ptr->voidptr_4);
  node_ptr = (void *) item_ptr;
  while (1)
  {
    if (aux_ptr != 0)
    {
      temp_ptr = (void *) object_ptr;
      if (((void *) object_ptr) != aux_ptr)
      {
        if (((*aux_ptr) & 1) == 0)
        {
          FUN_33d3_00375bac(object_ptr, aux_ptr, (*aux_ptr) + 4);
          GT_STORE_P(node_ptr->ptr_4 , object_ptr);
        }
        else
        {
          object_ptr->u32_0 = (((u8 *) aux_ptr) - ((u8 *) object_ptr)) + (-4);
          object_ptr->u32_4 = 0;
          temp_ptr = aux_ptr;
          if (record_ptr == 0)
          {
            GT_STORE_P(value->ptr_38 , (void *) ((void *) object_ptr));
            record_ptr = (void *) object_ptr;
          }
          else
          {
            GT_STORE_P(record_ptr->ptr_4 , object_ptr);
            record_ptr = (void *) object_ptr;
          }
        }
      }
      object_ptr = (LocalView_p2r7_b12_00_00327b74_ptr2 *) ((((u8 *) temp_ptr) + ((*temp_ptr) & 0xfffffffc)) + 4);
    }
    if ((((void *) item_ptr) + (word * 8)) == (((void *) node_ptr) + 8))
      break;
    aux_ptr = GT_LOAD_P(void, node_ptr->voidptr_c);
    node_ptr = ((void *) node_ptr) + 8;
  }

  GT_STORE_P(value->ptr_3c , object_ptr);
  return;
}
