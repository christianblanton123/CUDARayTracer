#ifndef SPHEREH
#define SPHEREH

#include "hittable.h"

class sphere : public hittable {
public:
    __device__ sphere() {}
    __device__ sphere(vec3 cen, float r, material* m) : center1(cen), radius(r), mat(m), is_moving(false) 
    {
        vec3 rvec = vec3(radius, radius, radius);
        bbox = aabb(center1 - rvec, center1 + rvec);
    };
    __device__ sphere(vec3 cen1, vec3 cen2, float r, material* m) : center1(cen1), radius(r), mat(m), is_moving(true) 
    {
        auto rvec = vec3(radius, radius, radius);
        aabb box1(cen1 - rvec, cen1 + rvec);
        aabb box2(cen2 - rvec, cen2 + rvec);
        bbox = aabb(box1, box2);
        center_vec = cen2 - cen1;
    };
    __device__ virtual bool hit(const ray& r, interval ray_t, hit_record& rec) const;
    __device__ material* get_mat() { return mat; }
    __device__ aabb bounding_box() const override { return bbox; }
private:
    bool is_moving;
    vec3 center1;
    vec3 center_vec;
    float radius;
    material* mat;
    aabb bbox;
    __device__ vec3 sphere_center(float time) const {
        return center1 + time * center_vec;
    }

    __device__ static void get_sphere_uv(const vec3& p, float& u, float& v) {
        // p: a given point on the sphere of radius one, centered at the origin.
        // u: returned value [0,1] of angle around the Y axis from X=-1.
        // v: returned value [0,1] of angle from Y=-1 to Y=+1.
        //     <1 0 0> yields <0.50 0.50>       <-1  0  0> yields <0.00 0.50>
        //     <0 1 0> yields <0.50 1.00>       < 0 -1  0> yields <0.50 0.00>
        //     <0 0 1> yields <0.25 0.50>       < 0  0 -1> yields <0.75 0.50>

        float theta = acos(-p.y());
        float phi = atan2(-p.z(), p.x()) + M_PI;

        u = phi / (2 * M_PI);
        v = theta / M_PI;
    }
};

__device__ bool sphere::hit(const ray& r, interval ray_t, hit_record& rec) const {
    vec3 center = is_moving ? sphere_center(r.time()) : center1;
    vec3 oc = r.origin() - center;
    float a = dot(r.direction(), r.direction());
    float b = dot(oc, r.direction());
    float c = dot(oc, oc) - radius * radius;
    float discriminant = b * b - a * c;
    float sqrtd = sqrt(discriminant);
    if (discriminant > 0) {
        float root  = (-b - sqrtd) / a;
        if (!ray_t.surrounds(root)) {
            root = (-b + sqrtd) / a;
            if (!ray_t.surrounds(root)) {
                return false;
            }

        }
        rec.t = root;
        rec.p = r.at(rec.t);
        vec3 outward_normal = (rec.p - center) / radius;
        rec.mat = mat;
        rec.set_face_normal(r, outward_normal);
        get_sphere_uv(outward_normal, rec.u, rec.v);
        return true;
       
    }
    return false;
}


#endif