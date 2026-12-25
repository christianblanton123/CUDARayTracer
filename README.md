# CUDARayTracer
Based off of Peter Shirley's [Raytracing in one weekend](https://raytracing.github.io/) and Roger Allen's [Accelerated Ray Tracing in One Weekend in CUDA](https://developer.nvidia.com/blog/accelerated-ray-tracing-cuda/).

![A basketball bouncing across a gym floor, turning from leather to glass to metal](bounce.webp)

Rendered with this ray tracer. The scene in `main.cu` is a simpler one, with an Earth globe.

The scene textures follow [Ray Tracing: The Next Week](https://raytracing.github.io/books/RayTracingTheNextWeek.html), which also supplies `rtw_stb_image.h` and `earthmap.jpg`.

How to run in Rider or Visual Studio, with or without an NVIDIA card:
- Open `CUDARayTracer.sln`
- Pick `Release` and run `CPURayTracer`, or `CUDARayTracer` with an NVIDIA card and CUDA 12.3
- Open `CUDARayTracer/render.png`

How to run from the `CUDARayTracer` folder on a command line:
- NVIDIA card: `nvcc main.cu -o main_cuda`, then `./main_cuda`
- Processor, on Linux: `g++ -std=c++17 -O3 -pthread -I cpu -x c++ main.cu -o main_cpu`, then `./main_cpu`
