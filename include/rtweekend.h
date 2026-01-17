#ifndef RTWEEKEND_H
#define RTWEEKEND_H

#include <cmath>
#include <iostream>
#include <limits>
#include <memory>
#include <cstdlib>
#include <random>

// Constants

const double infinity = std::numeric_limits<double>::infinity();
const double pi = 3.1415926535897932385;

// Utility Functions

inline double degrees_to_radians(double degrees) {
    return degrees * pi / 180.0;
}

inline double random_nb() {
    thread_local static std::mt19937 generator;
    thread_local static std::uniform_real_distribution<double> distribution(0.0, 1.0);
    return distribution(generator);
}

inline double random_min_max(double min, double max){
    return min + random_nb()*(max-min);
}   

// Common Headers

#include "color.h"
#include "interval.h"
#include "ray.h"
#include "vector.h"


#endif