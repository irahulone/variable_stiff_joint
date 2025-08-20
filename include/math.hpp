#define _USE_MATH_DEFINES
#include <cmath>

#define TAU 2*M_PI
#define RAD_TO_DEG 180.0/M_PI
#define DEG_TO_RAD M_PI/180.0

template <typename T> 
int signum(T val) {
    return (T(0) < val) - (val < T(0));
}