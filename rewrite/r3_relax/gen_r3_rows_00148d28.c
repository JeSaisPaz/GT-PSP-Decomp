/* GT PSP EBOOT 0x00148d28 - allocate and initialise an array of 0x2100-byte blocks. */
#include "r3_relax.h"

typedef struct R3InitBlock {
  GT_PTR32(GT_PTR32(u8)) callback_00;              /* +0x00 */
  u32 field_04;                  /* +0x04 */
  u32 field_08;                  /* +0x08 */
  u8 pad_0C[0x19a4];             /* +0x0c..+0x19af */
  u8 script_19B0[0x4c0];         /* +0x19b0..+0x1e6f */
  u32 handles_1E70[4][14];       /* +0x1e70..+0x1f4f */
  u8 pad_1F50[0xb0];             /* +0x1f50..+0x1fff */
  u8 tail_2000[0x100];           /* +0x2000..+0x20ff */
} R3InitBlock;
#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3InitBlock) == 0x2100, "R3InitBlock size");
_Static_assert(offsetof(R3InitBlock, script_19B0) == 0x19b0, "R3InitBlock script_19B0");
_Static_assert(offsetof(R3InitBlock, handles_1E70) == 0x1e70, "R3InitBlock handles_1E70");
_Static_assert(offsetof(R3InitBlock, tail_2000) == 0x2000, "R3InitBlock tail_2000");
#endif

typedef struct R3InitPool {
  u32 pad_00;                    /* +0x00 */
  s32 count_04;                  /* +0x04 */
  R3InitBlock blocks[];          /* +0x08.. */
} R3InitPool;
_Static_assert(offsetof(R3InitPool, count_04) == 0x04, "R3InitPool count_04");
_Static_assert(offsetof(R3InitPool, blocks) == 0x08, "R3InitPool blocks");

struct R3InitPoolOwner {
  u8 pad_00[4];                  /* +0x00..+0x03 */
  GT_PTR32(R3InitBlock) blocks_04;        /* +0x04 */
  s32 count_08;                  /* +0x08 */
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R3InitPoolOwner, blocks_04) == 0x04, "R3InitPoolOwner blocks_04");
_Static_assert(offsetof(R3InitPoolOwner, count_08) == 0x08, "R3InitPoolOwner count_08");
#endif

void gen_r3_rows_00148d28(R3InitPoolOwner *value, s32 count)
{
  R3InitPool *pool = (R3InitPool *) gen_callee_0036061c((u32) ((count * 0x2100) + 8));
  s32 index;
  s32 sub;
  pool->count_04 = count;
  if (count != 0)
  {
    index = 0;
    do
    {
      R3InitBlock *block = &pool->blocks[index];
      GT_STORE_P(block->callback_00 , gen_tbl_004c2828);
      block->field_08 = 0;
      gen_callee_00154324(block->script_19B0);
      for (sub = 0; sub < 4; ++sub)
      {
        gen_callee_001505bc(block->handles_1E70[sub]);
      }
      index = index + 1;
      gen_callee_00145aec(block->tail_2000);
    }
    while (index != count);
  }
  GT_STORE_P(value->blocks_04 , pool->blocks);
  value->count_08 = count;
  if (0 < count)
  {
    R3InitBlock *block = &pool->blocks[0];
    index = 0;
    do
    {
      index = index + 1;
      block->field_04 = 0;
      block->field_08 = 0;
      block = block + 1;
    }
    while (count != index);
  }
}
