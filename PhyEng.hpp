#pragma once
#include "shapes.hpp"
#include <vector>

struct Contact {

    bool hit = false;
    Vec2 norm;      
    float pen = 0.0f;
    Vec2 pt;       
    
};

class PhysicsEngine {
    
private:

    void SweepAndPrune(std::vector<Body*>& bodies, float dt);
    void ResolvePair(Body& a, Body& b, float dt);

    Contact CheckSphereSphere(const Sphere& a, const Sphere& b);
    Contact CheckPolyPoly(const PolyBody& a, const PolyBody& b);
    Contact CheckSpherePoly(const Sphere& s, const PolyBody& p);

    void ResolveContact(Body& a, Body& b, const Contact& c, float dt);
    void ResolveWalls(Body& b, float dt);

public:

    int bound_w;
    int bound_h;

    float grav_str = 9.8f;
    float air_drag = 0.01f;
    float obj_fric = 0.99f;
    float wall_fric = 0.95f;

    PhysicsEngine(int w, int h);
    void StepSim(std::vector<Body*>& bodies, float dt);

};