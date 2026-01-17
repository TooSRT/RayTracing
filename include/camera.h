#ifndef CAMERA_H
#define CAMERA_H

#include "hittable.h"
#include "material.h"
#include <fstream>
#include <omp.h>

class Camera {
    private:
        int height;
        double pixel_samples_scale;  // Color scale factor for a sum of pixel samples
        point3 camera_center;
        point3 pixel00_loc;
        vec3 delta_u;
        vec3 delta_v;
        vec3   u, v, w;  // Camera frame basis vectors
        vec3   defocus_disk_u;   // Defocus disk horizontal radius
        vec3   defocus_disk_v;   // Defocus disk vertical radius

        void initialize(){
            height =  int(width / ar);
            height = (height < 1) ? 1 : height;

            pixel_samples_scale = 1. / samples_per_pixel;

            camera_center = lookfrom;

            // Camera
            auto theta = degrees_to_radians(vfov);
            auto h = std::tan(theta/2);
            auto viewport_height = 2 * h * focus_dist;
            auto viewport_width = viewport_height * (double(width)/double(height));
            
            // Calculate the u,v,w unit basis vectors for the camera coordinate frame.
            w = unit_vector(lookfrom - lookat);
            u = unit_vector(cross(vup, w));
            v = cross(w, u);

            // Calculate the vectors across the horizontal and down the vertical viewport edges.
            vec3 viewport_u = u * viewport_width;    // Vector across viewport horizontal edge
            vec3 viewport_v = -v * viewport_height;  // Vector down viewport vertical edge

            delta_u = viewport_u/width;
            delta_v = viewport_v/double(height);
            
            auto viewport_upper_left = camera_center - (w * focus_dist) - viewport_u/2 - viewport_v/2;

            pixel00_loc = viewport_upper_left + (delta_u + delta_v) * 0.5;

            // Calculate the camera defocus disk basis vectors.
            auto defocus_radius = focus_dist * std::tan(degrees_to_radians(defocus_angle / 2));
            defocus_disk_u = u * defocus_radius;
            defocus_disk_v = v * defocus_radius;
        }

        color ray_color(const Ray& r, int depth, const hittable& world) const {
            if (depth <= 0){
                return color(0,0,0);
            }
            
            hit_record rec;
            if (world.hit(r, interval(0.001, infinity), rec)) {
                Ray scattered;
                color attenuation;
                if (rec.mat->scatter(r, rec, attenuation, scattered))
                    return ray_color(scattered, depth-1, world) * attenuation  ;
                return color(0,0,0);
            }

            vec3 unit_direction = r.getDirection().normalize();
            auto a = 0.5*(unit_direction.y() + 1.0);
            return color(1.0, 1.0, 1.0)*(1.0-a) + color(0.5, 0.7, 1.0)*a;
        }

        // generate random sample within the unit square
        vec3 sample_square() const {
            return vec3(random_nb() - 0.5, random_nb() - 0.5, 0);
        }

        point3 defocus_disk_sample() const {
            // Returns a random point in the camera defocus disk.
            auto p = random_in_unit_disk();
            return camera_center + (defocus_disk_u* p[0]) + (defocus_disk_v*p[1]);
        }

        // Return a new ray on the sampled pixels
        Ray get_ray(int i, int j) const {
            vec3 offset = sample_square();

            auto pixel_center =
                pixel00_loc
                + delta_u * i
                + delta_v * j;

            auto pixel_sample =
                pixel_center
                + delta_u * offset.x()
                + delta_v * offset.y();

            auto ray_origin = (defocus_angle <= 0) ? camera_center : defocus_disk_sample();

            auto ray_direction = pixel_sample - ray_origin;

            return Ray(ray_origin, ray_direction);
        }

    public:
        
        // Create image
        double ar = 16./9.; // width/height
        int width = 100;    // image width
        int samples_per_pixel = 10; // nb of random samples for each pixel
        int max_depth = 10;
        double vfov = 90;  // Vertical view angle (field of view)

        point3 lookfrom = point3(0,0,0);   // Point camera is looking from
        point3 lookat   = point3(0,0,-1);  // Point camera is looking at
        vec3   vup      = vec3(0,1,0);     // Camera-relative "up" direction

        double defocus_angle = 0;  // Variation angle of rays through each pixel
        double focus_dist = 10;    // Distance from camera lookfrom point to plane of perfect focus

        void render(const hittable& world){

            initialize();

            std::ofstream image("image.ppm");

            if (!image) {
                std::cerr<<"Could not open ppm image \n";
            }

            // set size of the image 
            image << "P3\n" << width << ' ' << height << "\n255\n";

            // set the colors of the image   
            for (int y = 0; y < height; y++){
                for (int x = 0; x < width; x++){
                    color pixel_color(0,0,0);
                    for (int sample = 0; sample < samples_per_pixel; sample++) {
                        Ray r = get_ray(x, y);
                        pixel_color += ray_color(r, max_depth, world);
                    }
                    write_color(image, pixel_color * pixel_samples_scale);
                }
                image << "\n";
            }

            image.close();

            std::cout << "PPM image created \n";
        }
};

#endif