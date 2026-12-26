/* GT PSP EBOOT 0x002c5cc8 - create or find a play group and fill it from names or a system list. */
#include "r5u_b11.h"

void *r5u_b11_002c5cc8(void *context, const char *name, u32 enabled_value)
{
  R5uB10PlayGroup_002c5b54 *group;
  R5uB10PlayEntry_002c5b54 *entry;
  R5uB10PlayEntry_002c5b54 *slot_entry GT_SLOT_INIT;
  GT_PTR32(const char) *names;
  GT_PTR32(const char) *name_scan;
  const char *part1;
  const char *part2;
  GT_PTR32(R5uB10PlayEntry_002c5b54) *end;
  GT_PTR32(char) names_buf[514];
  char formatted[1024];
  char formatted2[1024];
  void *zero_value GT_SLOT_INIT;
  u64 hash;
  u32 count;
  u32 current;
  u32 index;
  u32 total;
  u32 offset;
  u32 num;
  s32 resource;
  s32 result;

  hash = r5u_callee_00318e38(name);
  group = r5u_callee_002c59a4((s32)hash, (s32)(hash >> 32));
  if (group != 0)
  {
    return &group->f_28;
  }
  if ((enabled_value & 0xff) == 0)
  {
    return 0;
  }
  if (r5u_callee_00331fd8(name, r5u_str_004b0948) == 0)
  {
    part1 = r5u_callee_002cf54c();
    part2 = r5u_callee_004160c4(r5u_data_004fc138);
    r5u_callee_00333640(formatted, r5u_str_004b0950, part1, part2);
    names = r5u_callee_00438edc(r5u_data_004fc120);
    if (GT_LOAD_P(const char, names[0]) == 0)
    {
      return 0;
    }
    count = 0;
    name_scan = names;
    do
    {
      name_scan = name_scan + 1;
      count = count + 1;
    } while (GT_LOAD_P(const char, *name_scan) != 0);
    if (count == 0)
    {
      return 0;
    }
    group = r5u_callee_002c5a68(r5u_str_004b0948);
    current = (u32)(GT_LOAD_P(GT_PTR32(R5uB10PlayEntry_002c5b54), group->f_vec.f_4) - GT_LOAD_P(GT_PTR32(R5uB10PlayEntry_002c5b54), group->f_vec.f_0));
    zero_value = 0;
    if (count < current)
    {
      r5u_callee_004390c8(&group->f_vec, GT_LOAD_P(GT_PTR32(R5uB10PlayEntry_002c5b54), group->f_vec.f_0) + count, GT_LOAD_P(GT_PTR32(R5uB10PlayEntry_002c5b54), group->f_vec.f_4));
    }
    else
    {
      r5u_callee_00439298(&group->f_vec, GT_LOAD_P(GT_PTR32(R5uB10PlayEntry_002c5b54), group->f_vec.f_4), count - current, &zero_value);
    }
    total = 0;
    index = 0;
    while (index < count)
    {
      entry = r5u_callee_0035e344(0x14);
      r5u_callee_002d1590(entry);
      GT_STORE_P(GT_LOAD_P(GT_PTR32(R5uB10PlayEntry_002c5b54), group->f_vec.f_0)[index], entry);
      r5u_callee_00333640(formatted2, r5u_str_004b0950, formatted, GT_LOAD_P(const char, names[index]));
      result = r5u_callee_002d1460(entry, formatted2);
      if (result != 0)
      {
        r5u_callee_002d142c(entry);
        num = (u32)r5u_callee_002d8988(entry->f_10, 0);
        total = total + num;
      }
      index = index + 1;
    }
    r5u_callee_002cf6ac(group, (s32)total);
    offset = 0;
    index = 0;
    while (index < count)
    {
      entry = GT_LOAD_P(R5uB10PlayEntry_002c5b54, GT_LOAD_P(GT_PTR32(R5uB10PlayEntry_002c5b54), group->f_vec.f_0)[index]);
      resource = entry->f_10;
      num = (u32)r5u_callee_002d8988(resource, names_buf);
      r5u_callee_002c563c(group, resource, names_buf, (s32)num, (s32)index, (s32)offset);
      offset = offset + num;
      index = index + 1;
    }
  }
  else
  {
    group = r5u_callee_002c5a68(name);
    entry = r5u_callee_0035e344(0x14);
    r5u_callee_002d1590(entry);
    result = r5u_callee_002d1460(entry, name);
    if (result == 0)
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
    num = (u32)r5u_callee_002d8988(resource, names_buf);
    r5u_callee_002cf6ac(group, (s32)num);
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
    r5u_callee_002c563c(group, resource, names_buf, (s32)num, 0, 0);
  }
  if (group == 0)
  {
    return 0;
  }
  GT_STORE_P(group->f_28 , context);
  GT_STORE_P(group->f_2c , group);
  return &group->f_28;
}
