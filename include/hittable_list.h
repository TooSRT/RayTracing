#ifndef HITTABLE_LIST_H
#define HITTABLE_LIST_H

#include "hittable.h"
#include <vector>

class hittable_list : public hittable {

    public:    

        std::vector<std::shared_ptr<hittable>> hit_objects;  
        hittable_list() {}
        hittable_list(std::shared_ptr<hittable> hit_objects) {add(hit_objects);}
        
        void add(std::shared_ptr<hittable> object){
            hit_objects.push_back(object);
        }

        void clear() {hit_objects.clear();}

        /* Put a ray, look all the objects it touches and find the nearest one*/
        bool hit(const Ray& r, interval ray_t, hit_record& rec) const override {
            
            auto closest_so_far = ray_t.max;
            bool any_object_hit = false; // do we touch at least one object
            hit_record rec_temp;

            for (const auto& object : hit_objects) {
                bool hit_something = object->hit(r, interval(ray_t.min, closest_so_far), rec_temp);
                if (hit_something){ // we get a hit
                    any_object_hit = true;
                    if (rec_temp.t < closest_so_far){ // check if the object is closer than the former one
                        closest_so_far = rec_temp.t;
                        rec = rec_temp;
                    }
                }
            }

            return any_object_hit;
        }
};

#endif