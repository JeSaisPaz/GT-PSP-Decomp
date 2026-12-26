/* GT PSP EBOOT 0x00433540 - getter chain: *out = desc->second(desc->first(object)), the second returning a struct */
#include "r8u_t18.h"
#include "../include/gt_pmf.h"

void *r8u_pmf_00433540(void *out, const GtPmfChain *desc, void *object)
{
    void *result = gt_pmf_get(object, &desc->first);
    void *receiver = gt_pmf_receiver(result, &desc->second);

    ((GtPmfSretFn)gt_pmf_code(receiver, &desc->second))(out, receiver);
    return out;
}
