/* GT PSP EBOOT 0x00330fd4 - find the range holding `value`: along the owner's block list, the first
 * block whose last range ends after `value` is binary-searched. Returns the range index with
 * *out_block = that block, else ~(insertion index) and the block to insert into (the next block and
 * -1 when it is full), else the spare block at 0x16c with ~count while it has room, or 0 and -1. */
#include "gen_bulk2_2c_s.h"

s32 gen_pdi_find_range_00330fd4(GT_PTR32(GenPdiBlock) *out_block, GenPdiOwner *owner, u32 value)
{
    GenPdiBlock *block;
    s32 low;
    s32 high;
    s32 mid;

    for (block = GT_LOAD_P(GenPdiBlock, owner->blocks_168); block != 0; block = GT_LOAD_P(GenPdiBlock, block->next_4))
    {
        high = block->count_c - 1;
        if (value >= block->range_10[high].end_8)
            continue;
        low = 0;
        for (;;)
        {
            mid = (low + high) >> 1;
            if (value >= block->range_10[mid].start_4 && value < block->range_10[mid].end_8)
            {
                GT_STORE_P(*out_block, block);
                return mid;
            }
            if (low >= high)
                break;
            if (block->range_10[mid].start_4 < value)
                low = mid + 1;
            else
                high = mid;
        }
        if (value < block->range_10[mid].end_8)
        {
            GT_STORE_P(*out_block, block);
            return ~mid;
        }
        if (mid + 1 < 0x154)
        {
            GT_STORE_P(*out_block, block);
            return ~(mid + 1);
        }
        GT_STORE_P(*out_block, GT_LOAD_P(GenPdiBlock, block->next_4));
        return -1;
    }
    block = GT_LOAD_P(GenPdiBlock, owner->spare_16c);
    if (block != 0 && (u32) block->count_c < 0x154)
    {
        GT_STORE_P(*out_block, block);
        return ~block->count_c;
    }
    GT_STORE_P(*out_block, (GenPdiBlock *) 0);
    return -1;
}
