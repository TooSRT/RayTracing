#include "rtweekend.h"
#include "hittable.h"
#include "hittable_list.h"
#include "object.h"
#include "camera.h"

int main() {

    hittable_list world;

    auto ground_material = std::make_shared<Lambertian>(color(0.5, 0.5, 0.5));
    world.add(std::make_shared<Sphere>(point3(0,-1000,0), 1000, ground_material));

    for (int a = -6; a < 6; a++) {
        for (int b = -6; b < 6; b++) {
            auto choose_mat = random_nb();
            point3 center(a + 0.9*random_nb(), 0.2, b + 0.9*random_nb());

            if ((center - point3(4, 0.2, 0)).length() > 0.9) {
                std::shared_ptr<Material> object_material;

                if (choose_mat < 0.7) {
                    auto albedo = color::random_v() * color::random_v();
                    object_material = std::make_shared<Lambertian>(albedo);
                    
                    point3 box_min(center.x() - 0.15, 0, center.z() - 0.15);
                    point3 box_max(center.x() + 0.15, 0.3, center.z() + 0.15);
                    world.add(std::make_shared<Box>(box_min, box_max, object_material));

                } else if (choose_mat < 0.90) {
                    auto albedo = color::random_v(0.5, 1);
                    auto fuzz = random_min_max(0, 0.5);
                    object_material = std::make_shared<Metal>(albedo, fuzz);
                    world.add(std::make_shared<Sphere>(center, 0.2, object_material));
                } else {
                    object_material = std::make_shared<dielectric>(1.5);
                    world.add(std::make_shared<Sphere>(center, 0.2, object_material));
                }
            }
        }
    }

    auto material1 = std::make_shared<dielectric>(1.5);
    world.add(std::make_shared<Sphere>(point3(0, 1.5, 0), 1.5, material1));

    auto material3 = std::make_shared<Lambertian>(color(0.8, 0.1, 0.1));
    world.add(std::make_shared<Sphere>(point3(2, 0.5, 2), 0.5, material3));

    auto material4 = std::make_shared<Metal>(color(0.1, 0.8, 0.1), 0.1);
    world.add(std::make_shared<Sphere>(point3(-1.5, 0.5, 1.5), 0.5, material4));

    auto material5 = std::make_shared<Lambertian>(color(0.1, 0.1, 0.9));
    world.add(std::make_shared<Sphere>(point3(-2, 0.3, -2), 0.3, material5));
    
    auto material6 = std::make_shared<Metal>(color(0.9, 0.6, 0.2), 0.3);
    world.add(std::make_shared<Sphere>(point3(3, 0.4, -2), 0.4, material6));

    Camera cam;

    cam.ar      = 16. / 9.;
    cam.width   = 800; 
    cam.samples_per_pixel = 100;
    cam.max_depth         = 50;

    cam.vfov     = 20;
    cam.lookfrom = point3(13,2,3);
    cam.lookat   = point3(0,0,0);
    cam.vup      = vec3(0,1,0);

    cam.defocus_angle = 0.6;
    cam.focus_dist    = 10.;

    cam.render(world);

    return 0;
}