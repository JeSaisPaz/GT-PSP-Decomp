/* GT PSP EBOOT 0x002c6a20 - scan a directory and list matching .edat files. */
#include "r5u_b10.h"

u32 r5u_b10_002c6a20(void *context, const char *path, R5uB10DirRecord_002c6a20 *records,
                    u32 capacity, u32 *count_out)
{
  R5uB10DirEnt_002c6a20 entry;
  R5uB10DirRecord_002c6a20 *record;
  s32 fd;
  s32 result;
  u32 loop_index;
  u32 written;
  u32 length;

  (void)context;
  if (path == 0)
  {
    return 0x80001000;
  }
  if (records != 0 && capacity == 0)
  {
    return 0x80001000;
  }
  if (count_out == 0)
  {
    return 0x80001000;
  }
  *count_out = 0;
  fd = sceIoDopen(path);
  if (fd < 0)
  {
    return r5u_callee_002c6144(fd);
  }
  written = 0;
  loop_index = 0;
  while (loop_index < 0x80)
  {
    entry.f_158 = 0;
    result = sceIoDread(fd, &entry);
    if (result < 0)
    {
      break;
    }
    if (result == 0)
    {
      *count_out = written;
      break;
    }
    if (r5u_callee_00331fd8(entry.f_58, r5u_str_004b09c0) != 0)
    {
      if (r5u_callee_00331fd8(entry.f_58, r5u_str_004b09c4) != 0 &&
          (entry.f_0 & 0xf000) == 0x2000)
      {
        length = r5u_callee_00331f60(entry.f_58);
        if (length >= 8 &&
            r5u_callee_00378598(entry.f_58, r5u_str_004b09c8, 3) == 0 &&
            r5u_callee_00378598(entry.f_58 + length - 5, r5u_str_004b09cc, 5) == 0)
        {
          if (records != 0)
          {
            if (written < capacity)
            {
              record = &records[written];
              r5u_callee_00378830(record->f_0, entry.f_58, 0x40);
              record->f_40 = entry.f_8;
              written = written + 1;
            }
          }
          else
          {
            written = written + 1;
          }
        }
      }
    }
    loop_index = loop_index + 1;
  }
  sceIoDclose(fd);
  return 0;
}
