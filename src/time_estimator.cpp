#include "time_estimator.h"
#include <cmath>

float estimate_time(float error, float velocity) {
    if (fabs(velocity) < 0.01f) return -1.0f;
    return fabs(error / velocity);
}