#ifndef VECTOR_H
#define VECTOR_H

#include "rtweekend.h"

class vec3 {
    public:
        double e[3];

        vec3() : e{0,0,0} {}
        vec3(double x, double y, double z) : e{x,y,z} {}

        double x() const {return e[0];}
        double y() const {return e[1];}
        double z() const {return e[2];}

        void setX(const double& vx) {e[0] = vx;}
        void setY(const double& vy) {e[1] = vy;}
        void setZ(const double& vz) {e[2] = vz;}

        vec3& operator+=(const vec3& other) {
            e[0] += other.e[0];
            e[1] += other.e[1];
            e[2] += other.e[2];
            return *this;
        }

        vec3& operator-=(const vec3& other) {
            e[0] -= other.e[0];
            e[1] -= other.e[1];
            e[2] -= other.e[2];
            return *this;
        }     

        vec3& operator*=(const double a){
            e[0] *= a;
            e[1] *= a;
            e[2] *= a;
            return *this;
        }

        vec3& operator/=(const double a) {
            e[0] /= a;
            e[1] /= a;
            e[2] /= a;
            return *this;
        }

        vec3 operator-() const {
            return vec3(-e[0], -e[1], -e[2]);
        }

        vec3 operator+(const vec3& v1) const {
            return vec3(v1.e[0] + e[0], v1.e[1] + e[1], v1.e[2] + e[2]);
        }

        vec3 operator-(const vec3& v1) const {
            return vec3(e[0] - v1.e[0],  e[1] - v1.e[1],  e[2] - v1.e[2]);
        }

        vec3 operator/(const double a) const {
            return vec3(e[0]/a, e[1]/a, e[2]/a);
        }

        vec3 operator*(const double a) const {
            return vec3(e[0] * a, e[1] * a, e[2] * a);
        }

        double operator[](int i) const {
            return e[i];
        }

        double& operator[](int i) {
            return e[i];
        }

        double length() const {
            return std::sqrt(length_squared());
        }

        double length_squared() const {
            return e[0]*e[0] + e[1]*e[1] + e[2]*e[2];
        }

        vec3 normalize(){
            return *this / length();
        }

        static vec3 random_v(){
            return vec3(random_nb(), random_nb(), random_nb());
        }

        static vec3 random_v(double min, double max){
            return vec3(random_min_max(min,max), random_min_max(min,max), random_min_max(min,max));
        }

        bool near_zero() const {
            auto tol = 1e-8;
            return (std::fabs(e[0]) < tol) && (std::fabs(e[1]) < tol) && (std::fabs(e[2]) < tol) ;
        }

};

inline vec3 operator*(const vec3& u, const vec3& v) {
    return vec3(u.e[0] * v.e[0], u.e[1] * v.e[1], u.e[2] * v.e[2]);
}

inline vec3 unit_vector(const vec3& v) {
    return v / v.length();
}

inline std::ostream& operator<<(std::ostream& out, const vec3& v) {
    return out << v.x() << " " << v.y() << " " << v.z();
}

inline double dot(const vec3& v1, const vec3& v2) {
    return v1.e[0]*v2.e[0] + v1.e[1]*v2.e[1] + v1.e[2]*v2.e[2] ;    
}

inline vec3 cross(const vec3& v1, const vec3 v2) {
    return vec3(v1.e[1] * v2.e[2] - v1.e[2] * v2.e[1],
                v1.e[2] * v2.e[0] - v1.e[0] * v2.e[2],
                v1.e[0] * v2.e[1] - v1.e[1] * v2.e[0]);
}

inline vec3 random_unit_vector(){
    while (true){
        vec3 random_p3 = vec3::random_v(-1, 1); // generate random point in unit cube
        auto lenght = random_p3.length_squared();
        // chck if it fits in unit sphere
        if (1e-160 < lenght && lenght <= 1){
            return random_p3/sqrt(lenght);
        }
    }
}

inline vec3 random_on_hemisphere(const vec3& normal){
    auto random_v = random_unit_vector(); 
    if (dot(random_v, normal) > 0.){ // got side of the hemisphere (outside)
        return random_v;
    }
    else {
        return -random_v;
    }
}

inline vec3 reflect(const vec3& v, const vec3& n) {
    return v - (n* dot(v,n)*2);
}

inline vec3 refract(const vec3& uv, const vec3& n, double etai_over_etat) {
        auto cos_theta = std::fmin(dot(-uv, n), 1.0);
        vec3 r_out_perp =  (uv + n*cos_theta) * etai_over_etat;
        vec3 r_out_parallel = n* (-std::sqrt(std::fabs(1.0 - r_out_perp.length_squared())));
        return r_out_perp + r_out_parallel;
}

inline vec3 random_in_unit_disk() {
    while (true) {
        auto p = vec3(random_min_max(-1,1), random_min_max(-1,1), 0);
        if (p.length_squared() < 1)
            return p;
    }
}

using point3 = vec3;


#endif 

