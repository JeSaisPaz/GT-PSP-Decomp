/* GT PSP EBOOT 0x002e38e8 - leaf helper */
#include "p2r9s_b11_00.h"
#define N8(o) (*(const s8 *) (node + (o)))
#define NU8(o) (*(const u8 *) (node + (o)))
#define N16(o) (*(const s16 *) (const void *) (node + (o)))
#define NU16(o) (*(const u16 *) (const void *) (node + (o)))
#define N32(o) (*(const u32 *) (const void *) (node + (o)))
#define R16(o) (*(s16 *) (void *) (rec + (o)))
#define RU16(o) (*(u16 *) (void *) (rec + (o)))
#define RU8(o) (rec[(o)])

/* Spawn the records of every node whose level window [b18, b19] holds the current level,
   then hand the first record to 0x2e35c0 if a record chain still has a free (negative) slot. */
void p2r9s_p2r9s_b11_00_002e38e8(u32 value, Arg1Object_f9a8e0 *value2)
{
  u32 key = value2->u32_4;
  u32 handle = value2->u32_8;
  s32 scale = value2->s32_14;
  s32 level = (s32) gt_u32_from_ptr(GT_LOAD_P(void, value2->voidptr_10));
  const u8 *node;
  u8 *rec;
  u8 *first = 0;
  s32 count;
  s32 i;
  s32 j;
  u32 flags;
  s32 t;

  FUN_002e353c((s32) value, key, 0);
  if (FUN_e041_002d81cc(handle) == 0)
    return;
  node = FUN_002d7f4c(handle, (s32) value2->u32_c, &count);
  if ((node != 0) && (0 < count))
  {
    for (i = 0; i < count; i = i + 1, node = node + N32(8))
    {
      if ((level < N8(0x18)) || (N8(0x19) < level))
        continue;
      flags = N32(0);
      rec = FUN_002e3618(value, key, (s32) handle, ((flags & 4) != 0) ? (u32) (NU8(0x1c) - 1000) : N32(0x34),
                         (u32) (s32) N8(0xc), NU8(0xd), (u32) (s32) N8(0xe), (u32) (s32) N8(0xf));
      if (rec == 0)
        goto hand_over;
      if (first == 0)
        first = rec;
      for (j = 0; j < *(s8 *) (rec + 0x36); j = j + 1)
        FUN_002eb874((u32) (s32) R16(0x38 + (j * 2)), 7, N32(0x28), N32(0x2c));
      if ((flags & 1) != 0)
      {
        R16(0x40) = (s16) ((scale * N16(0x20)) >> 0xc);
        RU16(0x42) = NU16(0x22);
      }
      else
      {
        R16(0x40) = (s16) scale;
        R16(0x48) = (s16) ((R16(0x48) * N16(0x20)) >> 0xc);
        R16(0x4a) = (s16) ((R16(0x4a) * N16(0x22)) >> 0xc);
      }
      RU16(0x44) = NU16(0x24);
      RU16(0x46) = NU16(0x26);
      if ((flags & 4) == 0)
      {
        t = (R16(0x4c) * N16(0x1e)) >> 0xc;
        if ((flags & 2) == 0)
          t = (t * FUN_002d586c((u32) (((level << 7) - (NU8(0x1c) * 0x80)) + N8(0x1d)))) >> 0xc;
        R16(0x4c) = (s16) t;
      }
      RU8(0x50) = NU8(0x30);
      RU8(0x51) = NU8(0x31);
      RU8(0x52) = NU8(0x32);
      RU8(0x53) = NU8(0x33);
      *(u32 *) (void *) (rec + 0x24) = gt_u32_from_ptr(node);
    }
    /* walk the chain from the first record; any negative slot id means it still needs placing */
    for (rec = first; rec != 0; )
    {
      const u8 *next;
      for (j = 0; j < *(s8 *) (rec + 0x36); j = j + 1)
      {
        if (R16(0x38 + (j * 2)) < 0)
          goto hand_over;
      }
      next = GT_LOAD_P(const u8, *(GT_PTR32(const u8) *) (void *) (rec + 4));
      rec = (*(const s32 *) (const void *) (next + 8) < 0) ? 0 : (u8 *) next;
    }
  }
  FUN_002d8230(handle);
  return;

  hand_over:
  if (first != 0)
    FUN_002e35c0(value, first);
  FUN_002d8230(handle);
}
