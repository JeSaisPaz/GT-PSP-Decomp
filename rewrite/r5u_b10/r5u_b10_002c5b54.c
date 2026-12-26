/* GT PSP EBOOT 0x002c5b54 - create or find a play group and register one entry. */
#include "r5u_b10.h"

void *r5u_b10_002c5b54(void *context, R5uB10PlayDesc_002c5b54 *desc)
{
  R5uB10PlayGroup_002c5b54 *group;
  R5uB10PlayEntry_002c5b54 *entry;
  R5uB10PlayEntry_002c5b54 *slot_entry GT_SLOT_INIT;
  GT_PTR32(R5uB10PlayEntry_002c5b54) *end;
  GT_PTR32(char) names[515];
  s32 key;
  s32 resource;
  s32 count;
  s32 success;

  key = desc->f_0;
  group = r5u_callee_002c59a4(key, key >> 31);
  if (group == 0)
  {
    group = r5u_callee_002c59f4(key, key >> 31);
    entry = r5u_callee_0035e344(0x14);
    r5u_callee_002d1590(entry);
    success = (s32)r5u_callee_002d1524(entry, desc);
    if (success == 0)
    {
      if (entry != 0)
      {
        GT_LOAD_FN(GtFn_R5uB10PlayEntryVt_002c5b54_f_4, GT_LOAD_P(R5uB10PlayEntryVt_002c5b54, entry->f_0)->f_4)(entry);
      }
      r5u_callee_002c5240(group);
      return 0;
    }
    r5u_callee_002d142c(entry);
    resource = entry->f_10;
    count = r5u_callee_002d8988(resource, names);
    r5u_callee_002cf6ac(group, count);
    slot_entry = entry;
    end = GT_LOAD_P(GT_PTR32(R5uB10PlayEntry_002c5b54), group->f_vec.f_4);
    if (end == GT_LOAD_P(GT_PTR32(R5uB10PlayEntry_002c5b54), group->f_vec.f_8))
    {
      r5u_callee_0043912c(&group->f_vec, end, (GT_PTR32(R5uB10PlayEntry_002c5b54) *) &slot_entry);
    }
    else
    {
      if (end != 0)
      {
        GT_STORE_P(*end, entry);
      }
      GT_STORE_P(group->f_vec.f_4 , end + 1);
    }
    r5u_callee_002c563c(group, resource, names, count, 0, 0);
    if (group != 0)
    {
      GT_STORE_P(group->f_28 , context);
      GT_STORE_P(group->f_2c , group);
    }
    else
    {
      return 0;
    }
  }
  return &group->f_28;
}
