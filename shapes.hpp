#pragma once
#include "vec.hpp"
#include <vector>
#include <string>

enum class ShapeType { SPHERE, BOX, POLY };

class Body {

protected:

    static int next_id;
    int id;

public:

    Vec2 pos;
    Vec2 vel;
    Vec2 def_acc;
    Vec2 act_acc;

    float ang = 0.0f;    
    float ang_vel = 0.0f;
    float torque = 0.0f;

    float mass;
    float inv_mass; // basically 1/mass = to make calc easier
    float moi = 0.0f;     
    float inv_moi = 0.0f; //same thing as inv_mass
    float elast;

    raylib::Color col;

    bool is_grabbed = false;
    bool is_sel = false;

    Body(Vec2 p, Vec2 v, Vec2 a, float m, float e, raylib::Color c);

    virtual ~Body() = default;

    void SetMass(float new_m);
    virtual void CalcInertia() = 0;

    void AddForce(const Vec2& f);
    void AddForceAt(const Vec2& f, const Vec2& pt);
    void ApplyImpulse(const Vec2& imp, const Vec2& r);

    virtual void Update(float dt, const Vec2& grav, float drag);

    virtual void Draw() const = 0;
    virtual void GetBounds(Vec2& min_b, Vec2& max_b) const = 0;
    virtual bool CheckPoint(const Vec2& pt) const = 0;

    virtual Body* Clone() const = 0;
    virtual ShapeType GetType() const = 0;
    virtual std::string GetLabel() const = 0;

    Body& operator+=(const Vec2& force);

    bool operator==(const Body& rhs) const;

    int GetId() const;

};

class Sphere : public Body {

public:

    float rad;

    Sphere(Vec2 p, Vec2 v, Vec2 a, float r, float m, float e, raylib::Color c);

    void CalcInertia() override;

    void Draw() const override;

    void GetBounds(Vec2& min_b, Vec2& max_b) const override;

    bool CheckPoint(const Vec2& pt) const override;

    Body* Clone() const override;

    ShapeType GetType() const override;

    std::string GetLabel() const override;

};

class PolyBody : public Body {

public:

    using Body::Body;

    virtual std::vector<Vec2> GetVerts() const = 0;

    void GetBounds(Vec2& min_b, Vec2& max_b) const override;

    bool CheckPoint(const Vec2& pt) const override;

};

class Box : public PolyBody {

public:

    float w;
    float h;

    Box(Vec2 p, Vec2 v, Vec2 a, float width, float height, float m, float e, raylib::Color c);

    void CalcInertia() override;

    std::vector<Vec2> GetVerts() const override;

    void Draw() const override;

    Body* Clone() const override;

    ShapeType GetType() const override;

    std::string GetLabel() const override;

};

class Polygon : public PolyBody {

public:

    float rad;
    int sides;

    Polygon(Vec2 p, Vec2 v, Vec2 a, float r, int s, float m, float e, raylib::Color c);

    void CalcInertia() override;

    std::vector<Vec2> GetVerts() const override;

    void Draw() const override;

    Body* Clone() const override;

    ShapeType GetType() const override;

    std::string GetLabel() const override;

};