/* GT PSP EBOOT 0x0040c15c - getter chain: desc->second(desc->first(object), value), value a float */
#include "gen_bulk2_3d_p.h"
#include "../include/gt_pmf.h"

void gen_pmf_0040c15c(const GtPmfGetSet *desc, void *object, float value)
{
    void *result = gt_pmf_get(object, &desc->first);
    void *receiver = gt_pmf_receiver(result, &desc->second);

    ((GtPmfSetFloatFn)gt_pmf_code(receiver, &desc->second))(receiver, value);
}
