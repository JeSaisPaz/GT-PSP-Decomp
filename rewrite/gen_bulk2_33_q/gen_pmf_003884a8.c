/* GT PSP EBOOT 0x003884a8 - getter chain: desc->second(desc->first(object), value), value a float */
#include "gen_bulk2_33_q.h"
#include "../include/gt_pmf.h"

void gen_pmf_003884a8(const GtPmfGetSet *desc, void *object, float value)
{
    void *result = gt_pmf_get(object, &desc->first);
    void *receiver = gt_pmf_receiver(result, &desc->second);

    ((GtPmfSetFloatFn)gt_pmf_code(receiver, &desc->second))(receiver, value);
}
