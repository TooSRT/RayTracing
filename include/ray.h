#ifndef RAY_H
#define RAY_H

#include "vector.h"

class Ray {
    private:
        point3 origin;
        vec3 direction;

    public:

        Ray() : origin(vec3()), direction(vec3()) {}

        Ray(const vec3& o, const vec3& d) : origin(o), direction(d) {}

        vec3 getOrigin() const {return origin;}
        vec3 getDirection() const {return direction;}

        point3 at(double t) const {
            return origin + direction * t;
        }

};

#endif