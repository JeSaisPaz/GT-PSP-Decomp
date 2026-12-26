/* GT PSP EBOOT 0x003ec418 - getter chain: desc->second(desc->first(object), value), value a float */
#include "g2m_b15.h"
#include "../include/gt_pmf.h"

void gen_pmf_003ec418(const GtPmfGetSet *desc, void *object, float value)
{
    void *result = gt_pmf_get(object, &desc->first);
    void *receiver = gt_pmf_receiver(result, &desc->second);

    ((GtPmfSetFloatFn)gt_pmf_code(receiver, &desc->second))(receiver, value);
}
