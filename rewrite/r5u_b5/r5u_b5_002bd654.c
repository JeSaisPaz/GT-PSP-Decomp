/* GT PSP EBOOT 0x002bd654 - iterate 0x2c-byte elements and mark active ones. */
#include "r5u_b5.h"

void r5u_b5_002bd654(R5uB5Arg_002bd654 *arg)
{
 u32 index;
 u32 count;
 arg->f_40 = 0;
 count = arg->f_3c;
 if (count != 0)
 {
  index = 0;
  while (index < count)
  {
   R5uB5Elem_002bd654 *element;
   element = &GT_LOAD_P(R5uB5Elem_002bd654, arg->f_38)[index];
   GT_LOAD_FN(GtFn_R5uB5Vt_002bd654_f_24, GT_LOAD_P(R5uB5Vt_002bd654, element->f_0)->f_24)(element);
   element = &GT_LOAD_P(R5uB5Elem_002bd654, arg->f_38)[index];
   if (element->f_8 != 0)
   {
    element->f_20 = element->f_20 | 2;
   }
   index = index + 1;
   count = arg->f_3c;
  }
 }
}
