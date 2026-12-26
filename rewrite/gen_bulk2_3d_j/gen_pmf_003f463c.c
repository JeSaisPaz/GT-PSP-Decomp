/* GT PSP EBOOT 0x003f463c - getter chain: copy desc->second(desc->first(object)) into out */
#include "gen_bulk2_3d_j.h"
#include "../include/gt_pmf.h"

extern void gt_pmf_copy_00272abc(void *object, const void *object2);

void *gen_pmf_003f463c(void *out, const GtPmfChain *desc, void *object)
{
    void *value = gt_pmf_get(gt_pmf_get(object, &desc->first), &desc->second);

    gt_pmf_copy_00272abc(out, value);
    return out;
}
