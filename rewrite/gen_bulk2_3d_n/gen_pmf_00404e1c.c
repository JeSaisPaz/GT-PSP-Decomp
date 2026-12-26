/* GT PSP EBOOT 0x00404e1c - getter chain: copy desc->second(desc->first(object)) into out, then its word at +0x10 */
#include "gen_bulk2_3d_n.h"
#include "../include/gt_pmf.h"

extern void gt_pmf_copy_0016018c(void *object, const void *object2);

void *gen_pmf_00404e1c(void *out, const GtPmfChain *desc, void *object)
{
    void *value = gt_pmf_get(gt_pmf_get(object, &desc->first), &desc->second);

    gt_pmf_copy_0016018c(out, value);
    *(u32 *)(void *)((u8 *)out + 0x10) = *(const u32 *)(const void *)((const u8 *)value + 0x10);
    return out;
}
