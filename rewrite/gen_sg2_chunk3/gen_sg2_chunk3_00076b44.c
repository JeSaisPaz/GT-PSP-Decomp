/* GT PSP EBOOT 0x00076b44 - leaf helper */
#include "gen_sg2_chunk3.h"
#include "../include/gt_fpu.h"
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

void gen_sg2_chunk3_00076b44(float fvalue, GenObj_sg2_chunk3_arg0_7a0ea3 *object, u32 value2)
{
  GenObj_sg2_chunk3_00076b44_ptr *entry;
  void *handle;
  u32 offset;
  entry = GT_LOAD_P(GenObj_sg2_chunk3_00076b44_ptr, object->f_0);
  if (((u32)(__INTPTR_TYPE__) entry) != 0)
  {
    GT_LOAD_FN(GenVfn_00076b44_3, GT_LOAD_P(GenVt_00076b44_ptr, entry->f_0)->f_14)(fvalue, entry, value2, 0, 0);
    GT_LOAD_FN(GenVfn_00076b44_1, GT_LOAD_P(GenVt_00076b44_obj1, ((GenObj_sg2_chunk3_00076b44_obj1 *) GT_LOAD_P(GenObj_sg2_chunk3_00076b44_ptr, object->f_0))->f_0)->f_18)(0.016666668f, (void *) GT_LOAD_P(GenObj_sg2_chunk3_00076b44_ptr, object->f_0), 0, 0, 0);
    handle = (void *) GT_LOAD_P(void, object->f_c_ptr);
    if (0 < ((s32) (((u32)(__INTPTR_TYPE__) handle))))
    {
      offset = 0;
      do
      {
        if ((((-1) < ((s32) offset)) && (((s32) offset) < 0x18)) && (((((s32) ((u32 *) object)[(((s32) offset) >> 5) + 10]) >> (offset & 0x1f)) & 1U) != 0))
        {
          entry = (void *) GT_LOAD_FN(GenVfn_00076b44_2, GT_LOAD_P(GenVt_00076b44_obj1, ((GenObj_sg2_chunk3_00076b44_obj1 *) GT_LOAD_P(GenObj_sg2_chunk3_00076b44_ptr, object->f_0))->f_0)->f_50)((void *) GT_LOAD_P(GenObj_sg2_chunk3_00076b44_ptr, object->f_0), offset);
          if (((u32)(__INTPTR_TYPE__) entry) == 0)
          {
            handle = (void *) GT_LOAD_P(void, object->f_c_ptr);
          }
          else
          {
            GT_LOAD_FN(GenVfn_00076b44_4, GT_LOAD_P(GenVt_00076b44_ptr, entry->f_0)->f_d8)(entry);
            handle = (void *) GT_LOAD_P(void, object->f_c_ptr);
          }
        }
        offset = offset + 1;
      }
      while (((s32) (((u32) ((s32) offset)))) < ((s32) (((u32)(__INTPTR_TYPE__) handle))));
    }
  }
  return;
}
