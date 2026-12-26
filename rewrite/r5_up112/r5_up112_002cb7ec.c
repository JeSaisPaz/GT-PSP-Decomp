/* GT PSP EBOOT 0x002cb7ec - leaf helper */
#include "r5_up112.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r5_up112_002cb7ec(GenObj_up112_arg0_9516f9 *source, GenObj_up112_arg1_b3a878 *source_object)
{
  GenObj_up112_002cb7ec_tmp *node;
  GenObj_up112_arg1_b3a878 *next_node;
  GenObj_up112_002cb7ec_tmp2 *list_node;
  source = (GenObj_up112_arg0_9516f9 *) (((u8 *) (((void *) source) + (source->f_f8 * 0x18))) + 0x80);
  if (GT_LOAD_P(GenObj_up112_002cb7ec_tmp, source->f_14) == 0)
  {
    node = callee_00331da0(0x88);
    node->f_80_u32 = 0;
    node->f_84 = 0;
    GT_STORE_P(source->f_14_ptr1 , node);
    GT_STORE_P(source->f_18_ptr4 , (void *) node);
    GT_STORE_P(source->f_c_ptr1 , GT_LOAD_P(GenObj_up112_002cb7ec_tmp, source->f_14));
    source->f_10 = source->f_18_u32;
    label_1:
    next_node = (void *) GT_LOAD_P(void, source->f_18_ptr3);

  }
  else
  {
    if (((void *) GT_LOAD_P(void, source->f_18_ptr3)) == ((GenObj_up112_GenObjNest_002cb7ec_1 *) (((u8 *) GT_LOAD_P(GenObj_up112_002cb7ec_tmp, source->f_14)) + 0x80)))
    {
      list_node = (void *) GT_LOAD_P(GenObj_up112_002cb7ec_tmp, source->f_14);
      node = callee_00331da0(0x88);
      GT_STORE_P(node->f_80_ptr3 , (void *) list_node);
      node->f_84 = 0;
      if (list_node != 0)
      {
        GT_STORE_P(list_node->f_84_ptr1 , node);
      }
      GT_STORE_P(source->f_14_ptr1 , node);
      GT_STORE_P(source->f_18_ptr4 , (void *) node);
      goto label_1;
    }
    next_node = (void *) GT_LOAD_P(void, source->f_18_ptr3);
  }
  if (next_node != 0)
  {
    next_node->f_0 = source_object->f_0;
    node = GT_LOAD_P(GenObj_up112_002cb7ec_tmp, source_object->f_4);
    GT_STORE_P(next_node->f_4_ptr1 , node);
    if (node != 0)
    {
      node->f_4 = node->f_4 + 1;
    }
  }
  node = (GenObj_up112_002cb7ec_tmp *) (((u8 *) GT_LOAD_P(void, source->f_18_ptr3)) + 8);
  GT_STORE_P(source->f_18_ptr4 , (void *) node);
  if (((void *) node) == ((GenObj_up112_GenObjNest_002cb7ec_1 *) (((u8 *) GT_LOAD_P(GenObj_up112_002cb7ec_tmp, source->f_14)) + 0x80)))
  {
    node = GT_LOAD_P(void, GT_LOAD_P(GenObj_up112_002cb7ec_tmp, source->f_14)->f_84_ptr);
    if (node == 0)
    {
      node = GT_LOAD_P(GenObj_up112_002cb7ec_tmp, source->f_1c);
      goto label_2;
    }
    GT_STORE_P(source->f_18_ptr4 , (void *) node);
    GT_STORE_P(source->f_14_ptr1 , node);
  }
  node = GT_LOAD_P(GenObj_up112_002cb7ec_tmp, source->f_1c);
  label_2:
  GT_STORE_P(source->f_1c_ptr2 , ((void *) node) + 1);

  return;
}
