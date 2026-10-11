// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "assets/GameAssets.hpp"
#include "sim/Simulation.hpp"
#include <array>
namespace ra2 {
struct Point { double x=0,y=0; };
struct Camera {
    double x=0,y=0,zoom=1.5;
    bool operator==(const Camera&) const = default;
};
struct Face {
    std::array<Vec3,4> corners;
    std::uint8_t color=0,normal=0;
    int axis=0;
    std::size_t section=0;
};
class Renderer {
    const GameAssets& assets_;
    std::vector<std::uint32_t> ground_;
    std::vector<float> depth_;
    Camera previous_{};
    bool valid_=false;
    std::vector<Face> body_,turret_,barrel_;
    void terrain();
    void vehiclePart(const VehiclePart& model,const std::vector<Face>& mesh,std::uint16_t heading,const Simulation& sim);
    void triangle(const std::array<Vec3,3>& points,std::uint32_t color);
public:
    int width,height;
    Camera camera;
    std::vector<std::uint32_t> pixels;
    Renderer(const GameAssets& assets,int width,int height);
    Point project(double x,double y,double z=0) const;
    Position unproject(double x,double y,double z) const;
    void center(const Simulation& sim);
    void draw(const Simulation& sim);
    bool hitTank(const Simulation& sim,double x,double y) const;
    void writePpm(const std::filesystem::path& path) const;
};
}
