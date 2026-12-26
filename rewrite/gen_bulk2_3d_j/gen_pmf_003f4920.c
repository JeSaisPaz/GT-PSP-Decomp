/* GT PSP EBOOT 0x003f4920 - getter chain: *out = desc->second(desc->first(object)), the second returning a struct */
#include "gen_bulk2_3d_j.h"
#include "../include/gt_pmf.h"

void *gen_pmf_003f4920(void *out, const GtPmfChain *desc, void *object)
{
    void *result = gt_pmf_get(object, &desc->first);
    void *receiver = gt_pmf_receiver(result, &desc->second);

    ((GtPmfSretFn)gt_pmf_code(receiver, &desc->second))(out, receiver);
    return out;
}
