/* GT PSP EBOOT 0x0040f7d4 - getter chain: copy desc->second(desc->first(object)) into out */
#include "gen_bulk2_3d_q.h"
#include "../include/gt_pmf.h"

extern void gt_pmf_copy_001f6280(void *object, const void *object2);

void *gen_pmf_0040f7d4(void *out, const GtPmfChain *desc, void *object)
{
    void *value = gt_pmf_get(gt_pmf_get(object, &desc->first), &desc->second);

    gt_pmf_copy_001f6280(out, value);
    return out;
}
