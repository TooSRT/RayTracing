#ifndef OBJECT_H
#define OBJECT_H

#include "hittable.h"
#include "rtweekend.h"

class Sphere : public hittable {
    private:
        point3 center;
        double radius;
        std::shared_ptr<Material> mat;

    public:
        Sphere(const point3& center, double radius, std::shared_ptr<Material> mat)
            : center(center), radius(std::fmax(0,radius)), mat(mat) {}

        bool hit(const Ray& r, interval ray_t, hit_record& rec) const override {
            vec3 oc = r.getOrigin() - center; 
            
            auto a = r.getDirection().length_squared();
            auto half_b = dot(oc, r.getDirection());
            auto c = oc.length_squared() - radius*radius;

            auto discriminant = half_b*half_b - a*c;
            
            if (discriminant < 0) return false;
            auto sqrtd = sqrt(discriminant);

            auto root = (-half_b - sqrtd) / a;
            
            if (root <= ray_t.min || ray_t.max <= root) {
                root = (-half_b + sqrtd) / a;
                if (root <= ray_t.min || ray_t.max <= root)
                    return false;
            }

            rec.t = root;
            rec.pos = r.at(rec.t);
            
            vec3 outward_normal = (rec.pos - center) / radius;
            rec.set_face_normal(r, outward_normal);
            rec.mat = mat;

            return true;
        }

};

class Box : public hittable {
    public:
        Box(const point3& p0, const point3& p1, std::shared_ptr<Material> mat) 
            : box_min(p0), box_max(p1), mat_ptr(mat) {}

        bool hit(const Ray& r, interval ray_t, hit_record& rec) const override {
            auto t_min = ray_t.min;
            auto t_max = ray_t.max;

            // See which axes get touch
            int hit_axis = -1; 
            double hit_sign = 0;

            // Check all axis
            for (int axis = 0; axis < 3; axis++) {
                auto invD = 1.0 / r.getDirection()[axis];
                auto t0 = (box_min[axis] - r.getOrigin()[axis]) * invD;
                auto t1 = (box_max[axis] - r.getOrigin()[axis]) * invD;

                if (invD < 0.0) std::swap(t0, t1);

                if (t0 > t_min) {
                    t_min = t0;
                    hit_axis = axis;   
                    hit_sign = -1.0;   
                }
                
                if (t1 < t_max) t_max = t1;

                // we miss
                if (t_max <= t_min) return false;
            }

            // We touch the cube
            rec.t = t_min;
            rec.pos = r.at(rec.t);
            rec.mat = mat_ptr;

            // Compute the normal
            
            vec3 outward_normal(0,0,0);
            const double epsilon = 1e-4; //Tolerance
            
            auto p = rec.pos;
            if      (std::abs(p.x() - box_min.x()) < epsilon) outward_normal = vec3(-1, 0, 0);
            else if (std::abs(p.x() - box_max.x()) < epsilon) outward_normal = vec3( 1, 0, 0);
            else if (std::abs(p.y() - box_min.y()) < epsilon) outward_normal = vec3( 0,-1, 0);
            else if (std::abs(p.y() - box_max.y()) < epsilon) outward_normal = vec3( 0, 1, 0);
            else if (std::abs(p.z() - box_min.z()) < epsilon) outward_normal = vec3( 0, 0,-1);
            else if (std::abs(p.z() - box_max.z()) < epsilon) outward_normal = vec3( 0, 0, 1);

            rec.set_face_normal(r, outward_normal);
            
            return true;
        }

    private:
        point3 box_min;
        point3 box_max;
        std::shared_ptr<Material> mat_ptr;
};

#endif