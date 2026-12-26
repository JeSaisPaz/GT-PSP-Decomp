/* GT PSP EBOOT 0x000a1b3c - build the ratio table (scaled values and max-normalised points). */
#include "gtgarage.h"

void car_parameter_ratio_output(GtCarParameterHandle *h, CarParameterRatioOutput *out)
{
    CarParameterSpecRatios *r = &GT_LOAD_P(CarParameterSpec, GT_LOAD_P(CarParameterData, h->data)->spec)->ratios;
    s32 count = r->count;
    float max = 1.0f;
    s32 i;

    for (i = 0; i < count; ++i) {
        float point = (float)r->points_y[i + 1];

        if (max < point)
            max = point;
    }
    out->count_scaled = count << 1;
    if (count > 0) {
        for (i = 0; i < count; ++i) {
            out->rows[i].value_a = r->values_a[i] / 100.0f;
            out->rows[i].ratio_a = (float)r->points_x[i + 1] / max;
            out->rows[i].value_b = r->values_b[i + 1] / 100.0f;
            out->rows[i].ratio_b = (float)r->points_y[i + 1] / max;
        }
    }
}
