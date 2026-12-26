/* GT PSP EBOOT 0x002742d8 - leaf helper */
#include "r5_up46.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up46_002742d8(GenObj_up46_arg0_8f1a12 *source_object, GenObj_up46_arg1_de09aa *source)
{
  void *data_ptr;
  GenObj_up46_002742d8_tmp2 *node;
  GenObj_up46_002742d8_tmp3 *next_node;
  GenObj_up46_002742d8_tmp4 *list_node;
  callee_00257860(source_object);
  source_object->f_10_u32 = 0;
  data_ptr = (void *) GT_LOAD_P(void, source->f_c);
  node = (void *) GT_LOAD_P(GenObj_up46_002742d8_tmp4, source->f_10);
  GT_STORE_P(source_object->f_0 , gen_tbl_004cfc58);
  GT_STORE_P(source_object->f_c_ptr1 , data_ptr);
  if (node != 0)
  {
    node = callee_00257c20(0x240, 4);
    list_node = GT_LOAD_P(GenObj_up46_002742d8_tmp4, source->f_10);
    node->f_8_u32 = 0;
    next_node = GT_LOAD_P(GenObj_up46_002742d8_tmp3, list_node->f_8);
    node->f_14 = 0;
    node->f_4 = 0;
    GT_STORE_P(node->f_c_ptr3 , (void *) (&node->f_4));
    GT_STORE_P(node->f_10_ptr3 , (void *) (&node->f_4));
    if (next_node != 0)
    {
      next_node = callee_0042205c(node, (void *) next_node, gt_u32_from_ptr(&node->f_4));
      GT_STORE_P(node->f_8_ptr3 , (void *) next_node);
      while (next_node->f_8 != 0)
      {
        next_node = (void *) GT_LOAD_P(void, next_node->f_8_ptr);
      }

      GT_STORE_P(node->f_c_ptr1 , next_node);
      next_node = (void *) GT_LOAD_P(void, node->f_8_ptr2);
      while (next_node->f_c != 0)
      {
        next_node = (void *) GT_LOAD_P(void, next_node->f_c_ptr);
      }

      GT_STORE_P(node->f_10_ptr1 , next_node);
      node->f_14 = list_node->f_14;
    }
    GT_STORE_P(source_object->f_10_ptr3 , (void *) node);
  }
  return;
}
