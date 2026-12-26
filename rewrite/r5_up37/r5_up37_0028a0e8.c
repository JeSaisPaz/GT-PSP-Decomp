/* GT PSP EBOOT 0x0028a0e8 - leaf helper */
#include "r5_up37.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up37_0028a0e8(GenObj_up37_arg0_7d9583 *source, u8 input)
{
  GenFrame_0028a0e8 frame;
  u32 flags;
  GenObj_up37_0028a0e8_tmp2 *node;
  GT_PTR32(void) *data_ptr;
  u32 bits;
  GT_STORE_P(frame.f_20[0] , (GenObj_up37_GenObjNest_0028a0e8_1 *) callee_0035e344(0x24));
  node = (void *) GT_LOAD_P(void, source->f_50_ptr);
  GT_LOAD_P(GenObj_up37_GenObjNest_0028a0e8_1, frame.f_20[0])->f_20 = input;
  bits = node->f_1c;
  flags = node->f_18;
  GT_LOAD_P(GenObj_up37_GenObjNest_0028a0e8_1, frame.f_20[0])->f_21 = 0;
  GT_LOAD_P(GenObj_up37_GenObjNest_0028a0e8_1, frame.f_20[0])->f_1c = bits;
  GT_STORE_P(GT_LOAD_P(GenObj_up37_GenObjNest_0028a0e8_1, frame.f_20[0])->f_10_ptr , (void *) (((u8 *) GT_LOAD_P(GenObj_up37_GenObjNest_0028a0e8_1, frame.f_20[0])) + 4));
  GT_LOAD_P(GenObj_up37_GenObjNest_0028a0e8_1, frame.f_20[0])->f_18 = flags;
  GT_LOAD_P(GenObj_up37_GenObjNest_0028a0e8_1, frame.f_20[0])->f_14 = 0;
  GT_LOAD_P(GenObj_up37_GenObjNest_0028a0e8_1, frame.f_20[0])->f_4 = 0;
  GT_LOAD_P(GenObj_up37_GenObjNest_0028a0e8_1, frame.f_20[0])->f_8 = 0;
  GT_STORE_P(*((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(GenObj_up37_GenObjNest_0028a0e8_1, frame.f_20[0])) + 0xc)), (void *) (((u8 *) GT_LOAD_P(GenObj_up37_GenObjNest_0028a0e8_1, frame.f_20[0])) + 4));
  data_ptr = (void *) GT_LOAD_P(GenObj_up37_0028a0e8_tmp2, source->f_48);
  if (data_ptr == GT_LOAD_P(void, source->f_4c))
  {
    callee_00426be4(((void *) source) + 0x44, data_ptr, frame.f_20);
    node = GT_LOAD_P(GenObj_up37_0028a0e8_tmp2, source->f_48);
  }
  else
  {
    if (data_ptr == 0)
    {
      node = 0;
    }
    else
    {
      GT_STORE_P(*data_ptr, (void *) GT_LOAD_P(GenObj_up37_GenObjNest_0028a0e8_1, frame.f_20[0]));
      node = GT_LOAD_P(GenObj_up37_0028a0e8_tmp2, source->f_48);
    }
    node = ((void *) node) + 4;
    GT_STORE_P(source->f_48_ptr1 , node);
  }
  source->f_50 = *((u32 *) (((void *) node) + (-4)));
  return;
}
