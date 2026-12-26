/* GT PSP EBOOT 0x003e7f8c - getter chain: out[0..1] = the two floats desc->second(desc->first(object)) points at */
#include "gen_bulk2_3d_h.h"
#include "../include/gt_pmf.h"

void *gen_pmf_003e7f8c(void *out, const GtPmfChain *desc, void *object)
{
    const float *value = gt_pmf_get(gt_pmf_get(object, &desc->first), &desc->second);
    float *dest = out;

    dest[0] = value[0];
    dest[1] = value[1];
    return out;
}
