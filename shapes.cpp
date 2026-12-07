#include "shapes.hpp"
#include <algorithm>
#include <cmath>

int Body::next_id = 1;

Body::Body(Vec2 p, Vec2 v, Vec2 a, float m, float e, raylib::Color c) : id(next_id++), pos(p), vel(v), def_acc(a), act_acc(a), mass(m), elast(e), col(c) {

    inv_mass = (mass > 0.0f) ? 1.0f / mass : 0.0f;

}

void Body::SetMass(float new_m) {

    mass = new_m;
    inv_mass = (mass > 0.0f) ? 1.0f / mass : 0.0f;
    CalcInertia();

}

void Body::AddForce(const Vec2& f) {

    act_acc += f * inv_mass;

}

void Body::AddForceAt(const Vec2& f, const Vec2& pt) {

    AddForce(f);
    torque += (pt - pos).Cross(f);

}

void Body::ApplyImpulse(const Vec2& imp, const Vec2& r) {

    if (is_grabbed) return;
    vel += imp * inv_mass;
    ang_vel += r.Cross(imp) * inv_moi;

}

Body& Body::operator+=(const Vec2& force) {

    AddForce(force);
    return *this;

}

void Body::Update(float dt, const Vec2& grav, float drag) {

    if (is_grabbed) {

        act_acc = Vec2(0.0f, 0.0f);
        ang_vel = 0.0f;
        torque = 0.0f;
        return;
    }

    Vec2 tot_acc = (act_acc * 100.0f) + grav;
    vel += tot_acc * dt;
    vel -= vel * (drag * dt);
    pos += vel * dt;

    ang_vel += (torque * inv_moi) * dt;
    ang_vel -= ang_vel * (drag * 0.5f * dt);
    ang += ang_vel * dt;

    act_acc = def_acc;
    torque = 0.0f;

}

bool Body::operator==(const Body& rhs) const {
    
    return id == rhs.id;

}

int Body::GetId() const {
    
    return id; 

}

Sphere::Sphere(Vec2 p, Vec2 v, Vec2 a, float r, float m, float e, raylib::Color c) : Body(p, v, a, m, e, c), rad(r) {
    
    CalcInertia();

}

void Sphere::CalcInertia() {

    moi = 0.5f * mass * rad * rad;
    inv_moi = (moi > 0.0f) ? 1.0f / moi : 0.0f;

}

void Sphere::Draw() const {

    DrawCircleV(pos, rad, col);
    Vec2 edge = pos + Vec2(rad, 0.0f).Rotate(ang);
    DrawLineEx(pos, edge, 2.0f, raylib::Color::White().Fade(0.75f));

    if (is_sel) {

        DrawCircleLines((int)pos.x, (int)pos.y, rad + 2.0f, raylib::Color::Yellow());
        DrawCircleLines((int)pos.x, (int)pos.y, rad + 3.0f, raylib::Color::Orange());
    
    }

}

void Sphere::GetBounds(Vec2& min_b, Vec2& max_b) const {

    min_b = { pos.x - rad, pos.y - rad };
    max_b = { pos.x + rad, pos.y + rad };

}

bool Sphere::CheckPoint(const Vec2& pt) const {

    return CheckCollisionPointCircle(pt, pos, rad);

}

Body* Sphere::Clone() const {

    Sphere* copy = new Sphere(*this);
    copy->id = next_id++;
    copy->pos.x += rad * 2.0f;
    copy->is_sel = false;
    return copy;

}

std::string Sphere::GetLabel() const {

    return "Sphere #" + std::to_string(id);
}

ShapeType Sphere::GetType() const {
    
    return ShapeType::SPHERE; 

}

void PolyBody::GetBounds(Vec2& min_b, Vec2& max_b) const {

    std::vector<Vec2> verts = GetVerts();
    min_b = verts[0];
    max_b = verts[0];
    for (const auto& v : verts) {

        min_b.x = std::min(min_b.x, v.x);
        min_b.y = std::min(min_b.y, v.y);
        max_b.x = std::max(max_b.x, v.x);
        max_b.y = std::max(max_b.y, v.y);

    }

}

bool PolyBody::CheckPoint(const Vec2& pt) const {

    std::vector<Vec2> verts = GetVerts();
    bool inside = false;

    for (size_t i = 0, j = verts.size() - 1; i < verts.size(); j = i++) {

        if (((verts[i].y > pt.y) != (verts[j].y > pt.y)) && (pt.x < (verts[j].x - verts[i].x) * (pt.y - verts[i].y) / (verts[j].y - verts[i].y + 1e-6f) + verts[i].x)) {
            inside = !inside;

        }
    }

    return inside;

}

Box::Box(Vec2 p, Vec2 v, Vec2 a, float width, float height, float m, float e, raylib::Color c) : PolyBody(p, v, a, m, e, c), w(width), h(height) {
    
    CalcInertia();

}

void Box::CalcInertia() {

    moi = (1.0f / 12.0f) * mass * (w * w + h * h);
    inv_moi = (moi > 0.0f) ? 1.0f / moi : 0.0f;

}

std::vector<Vec2> Box::GetVerts() const {

    float hw = w * 0.5f;
    float hh = h * 0.5f;
    return {
        pos + Vec2(-hw, -hh).Rotate(ang),
        pos + Vec2( hw, -hh).Rotate(ang),
        pos + Vec2( hw,  hh).Rotate(ang),
        pos + Vec2(-hw,  hh).Rotate(ang)
    };

}

void Box::Draw() const {

    Rectangle rec = { pos.x, pos.y, w, h };
    Vector2 orig = { w * 0.5f, h * 0.5f };

    float deg = ang * RAD2DEG;

    DrawRectanglePro(rec, orig, deg, col);

    if (is_sel) {

        std::vector<Vec2> verts = GetVerts();

        for (size_t i = 0; i < verts.size(); ++i) {

            DrawLineEx(verts[i], verts[(i + 1) % verts.size()], 2.5f, raylib::Color::Orange());
        }

    }

}

Body* Box::Clone() const {

    Box* copy = new Box(*this);
    copy->id = next_id++;
    copy->pos.x += w;
    copy->is_sel = false;

    return copy;

}

std::string Box::GetLabel() const {

    return "Box #" + std::to_string(id);

}

ShapeType Box::GetType() const { 
    
    return ShapeType::BOX; 

}

Polygon::Polygon(Vec2 p, Vec2 v, Vec2 a, float r, int s, float m, float e, raylib::Color c) : PolyBody(p, v, a, m, e, c), rad(r), sides(std::max(3, s)) {
    
    CalcInertia();

}

void Polygon::CalcInertia() {

    float s = std::sin(PI / (float)sides);
    moi = 0.5f * mass * rad * rad * (1.0f - (2.0f / 3.0f) * s * s);
    inv_moi = (moi > 0.0f) ? 1.0f / moi : 0.0f;

}

std::vector<Vec2> Polygon::GetVerts() const {

    std::vector<Vec2> verts;

    verts.reserve(sides);
    float step = (2.0f * PI) / (float)sides;

    for (int i = 0; i < sides; ++i) {

        float theta = ang + i * step;
        verts.push_back(pos + Vec2(std::cos(theta) * rad, std::sin(theta) * rad));

    }

    return verts;

}

void Polygon::Draw() const {

    float deg = ang * RAD2DEG;

    DrawPoly(pos, sides, rad, deg, col);
    if (is_sel) {

        DrawPolyLinesEx(pos, sides, rad + 2.5f, deg, 2.0f, raylib::Color::Orange());
    
    }

}

Body* Polygon::Clone() const {

    Polygon* copy = new Polygon(*this);
    copy->id = next_id++;
    copy->pos.x += rad * 2.0f;
    copy->is_sel = false;
    return copy;

}

std::string Polygon::GetLabel() const {

    return std::to_string(sides) + "-Gon #" + std::to_string(id);
}

ShapeType Polygon::GetType() const {
    
    return ShapeType::POLY; 

}
