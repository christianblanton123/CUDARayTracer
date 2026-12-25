#ifndef TEXTURE_H
#define TEXTURE_H

#include "vec3.h"
#include "interval.h"

class texture {
public:
    __device__ virtual ~texture() {}

    __device__ virtual vec3 value(float u, float v, const vec3& p) const = 0;
};

class solid_color : public texture {
public:
    __device__ solid_color(vec3 c) : color_value(c) {}

    __device__ solid_color(float red, float green, float blue) : solid_color(vec3(red, green, blue)) {}

    __device__ vec3 value(float u, float v, const vec3& p) const override {
        return color_value;
    }

private:
    vec3 color_value;
};

class checker_texture : public texture {
public:
    __device__ checker_texture(float _scale, texture* _even, texture* _odd)
        : inv_scale(1.0f / _scale), even(_even), odd(_odd) {}

    __device__ checker_texture(float _scale, vec3 c1, vec3 c2)
        : inv_scale(1.0f / _scale),
        even(new solid_color(c1)),
        odd(new solid_color(c2))
    {}

    __device__ vec3 value(float u, float v, const vec3& p) const override {
        auto xInteger = static_cast<int>(floor(inv_scale * p.x()));
        auto yInteger = static_cast<int>(floor(inv_scale * p.y()));
        auto zInteger = static_cast<int>(floor(inv_scale * p.z()));

        bool isEven = (xInteger + yInteger + zInteger) % 2 == 0;

        return isEven ? even->value(u, v, p) : odd->value(u, v, p);
    }

private:
    float inv_scale;
    texture* even;
    texture* odd;
};

class image_texture : public texture {
public:
    __device__ image_texture(const unsigned char* _pixels, int _width, int _height)
        : pixels(_pixels), width(_width), height(_height) {}

    __device__ vec3 value(float u, float v, const vec3& p) const override {
        int i = static_cast<int>(interval(0, width - 1).clamp(u * width));
        int j = static_cast<int>(interval(0, height - 1).clamp((1.0f - v) * height));
        const unsigned char* pixel = pixels + 3 * (j * width + i);

        return vec3(pixel[0], pixel[1], pixel[2]) / 255.0f;
    }

private:
    const unsigned char* pixels;
    int width;
    int height;
};

#endif
