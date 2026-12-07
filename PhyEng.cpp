#include "PhyEng.hpp"
#include <algorithm>
#include <cmath>
#include <limits>

PhysicsEngine::PhysicsEngine(int w, int h) : bound_w(w), bound_h(h) {}
 
void PhysicsEngine::StepSim(std::vector<Body*>& bodies, float dt) {
    
    const int sub_steps = 8;
    const float sub_dt = dt / static_cast<float>(sub_steps);

    Vec2 gravity(0.0f, grav_str * 100.0f);
  
    for (int step = 0; step < sub_steps; ++step) {
        for (Body* body : bodies) {
            body->Update(sub_dt, gravity, air_drag);
        }

        for (Body* body : bodies) {
            ResolveWalls(*body, sub_dt);
        }
 
        SweepAndPrune(bodies, sub_dt);
    }
}

void PhysicsEngine::SweepAndPrune(std::vector<Body*>& bodies, float dt) {
    if (bodies.size() < 2) return;
 
    struct Interval {
        float min_x;
        float max_x;
        size_t index;
    };

    std::vector<Interval> intervals;
    intervals.reserve(bodies.size()); 

    for (size_t i = 0; i < bodies.size(); ++i) {
        Vec2 min_bounds, max_bounds;
        bodies[i]->GetBounds(min_bounds, max_bounds);

        float movement = bodies[i]->vel.x * dt;

        intervals.push_back({
            std::min(min_bounds.x, min_bounds.x + movement), 
            std::max(max_bounds.x, max_bounds.x + movement),
            i
        });
    }

    std::sort(intervals.begin(), intervals.end(),
        [](const Interval& a, const Interval& b) { 
            return a.min_x < b.min_x;
        });

    for (size_t i = 0; i < intervals.size(); ++i) {
        for (size_t j = i + 1; j < intervals.size(); ++j) {
            if (intervals[j].min_x > intervals[i].max_x) {
                break;
            }

            ResolvePair(
                *bodies[intervals[i].index],
                *bodies[intervals[j].index],
                dt
            );
        }  
    }
}

void PhysicsEngine::ResolvePair(Body& a, Body& b, float dt) {
    if (b.is_grabbed || b.inv_mass == 0.0f) {
        return; 
    }

    bool a_is_sphere = a.GetType() == ShapeType::SPHERE; 
    bool b_is_sphere = b.GetType() == ShapeType::SPHERE;
 
    Contact contact;

    if (a_is_sphere && b_is_sphere) {
        contact = CheckSphereSphere(
            static_cast<const Sphere&>(a),
            static_cast<const Sphere&>(b) 
        );

        if (contact.hit) { 
            ResolveContact(a, b, contact, dt);
        }
    }
    else if (!a_is_sphere && !b_is_sphere) { 
        contact = CheckPolyPoly(
            static_cast<const PolyBody&>(a),
            static_cast<const PolyBody&>(b)
        );

        if (contact.hit) {
            ResolveContact(a, b, contact, dt);  
        }
    }
    else if (a_is_sphere) {
        contact = CheckSpherePoly(
            static_cast<const Sphere&>(a),
            static_cast<const PolyBody&>(b)
        );

        if (contact.hit) {  
            ResolveContact(a, b, contact, dt);
        }
    }
    else {
        contact = CheckSpherePoly(
            static_cast<const Sphere&>(b),
            static_cast<const PolyBody&>(a)
        );  

        if (contact.hit) {
            ResolveContact(b, a, contact, dt);
        }
    }
}

Contact PhysicsEngine::CheckSphereSphere(const Sphere& a, const Sphere& b) {
    Contact contact; 

    Vec2 diff = b.pos - a.pos;
    float dist_sq = diff.LenSq();
    float radius_sum = a.rad + b.rad;

    if (dist_sq < radius_sum * radius_sum && dist_sq > 1e-6f) {
        float dist = std::sqrt(dist_sq);

        contact.hit = true;  
        contact.norm = diff / dist;
        contact.pen = radius_sum - dist;
        contact.pt = a.pos + contact.norm * a.rad;
    }

    return contact;
} 

static void ProjectVerts(
    const std::vector<Vec2>& verts,
    const Vec2& axis,
    float& min_p,
    float& max_p
) {
    min_p = max_p = verts[0].Dot(axis);

    for (size_t i = 1; i < verts.size(); ++i) { 
        float projection = verts[i].Dot(axis);

        if (projection < min_p) {
            min_p = projection;
        }

        if (projection > max_p) {
            max_p = projection;
        }
    }
}

Contact PhysicsEngine::CheckPolyPoly(const PolyBody& a, const PolyBody& b) {
    Contact contact;

    std::vector<Vec2> verts_a = a.GetVerts();
    std::vector<Vec2> verts_b = b.GetVerts();

    float min_overlap = std::numeric_limits<float>::max();
    Vec2 best_axis;

    auto TestAxes = [&](const std::vector<Vec2>& poly) -> bool {
        for (size_t i = 0; i < poly.size(); ++i) {
            Vec2 edge = poly[(i + 1) % poly.size()] - poly[i];
            Vec2 axis = Vec2(-edge.y, edge.x).Norm();

            float min_a, max_a, min_b, max_b;

            ProjectVerts(verts_a, axis, min_a, max_a);
            ProjectVerts(verts_b, axis, min_b, max_b);

            float overlap = std::min(max_a, max_b) -
                            std::max(min_a, min_b);

            if (overlap <= 0.0f) {
                return false;
            } 

            if (overlap < min_overlap) {
                min_overlap = overlap;
                best_axis = axis;
            }
        }

        return true;  
    };

    if (!TestAxes(verts_a) || !TestAxes(verts_b)) {
        return contact;
    }

    if ((b.pos - a.pos).Dot(best_axis) < 0.0f) {
        best_axis = -best_axis; 
    }

    Vec2 contact_sum(0.0f, 0.0f);
    int contact_count = 0;

    float max_a = -std::numeric_limits<float>::max();
 
    for (const auto& vertex : verts_a) {
        max_a = std::max(max_a, vertex.Dot(best_axis));
    }

    for (const auto& vertex : verts_b) {
        if (vertex.Dot(best_axis) <= max_a + 0.5f) {
            contact_sum += vertex; 
            ++contact_count;
        }
    }

    float min_b = std::numeric_limits<float>::max();

    for (const auto& vertex : verts_b) {
        min_b = std::min(min_b, vertex.Dot(best_axis)); 
    }

    for (const auto& vertex : verts_a) {
        if (vertex.Dot(best_axis) >= min_b - 0.5f) {
            contact_sum += vertex;
            ++contact_count;
        }
    }  

    contact.hit = true;
    contact.norm = best_axis;
    contact.pen = min_overlap;

    contact.pt = contact_count > 0 ? contact_sum / static_cast<float>(contact_count) : (a.pos + b.pos) * 0.5f; 

    return contact;
}

Contact PhysicsEngine::CheckSpherePoly(const Sphere& s, const PolyBody& p) {
    Contact contact;

    std::vector<Vec2> verts = p.GetVerts(); 

    float min_dist_sq = std::numeric_limits<float>::max();
    Vec2 closest_point;

    for (size_t i = 0; i < verts.size(); ++i) {
        Vec2 v1 = verts[i];
        Vec2 v2 = verts[(i + 1) % verts.size()];
        Vec2 edge = v2 - v1;  

        float len_sq = edge.LenSq();

        float t = (len_sq > 1e-6f)
            ? std::max(0.0f, std::min(1.0f,
                (s.pos - v1).Dot(edge) / len_sq))
            : 0.0f;

        Vec2 projected = v1 + edge * t; 
        float dist_sq = (s.pos - projected).LenSq();

        if (dist_sq < min_dist_sq) {
            min_dist_sq = dist_sq;
            closest_point = projected;
        }
    }

    bool inside = p.CheckPoint(s.pos); 
    float dist = std::sqrt(min_dist_sq);

    if (inside || dist < s.rad) {
        contact.hit = true;
        contact.pt = closest_point;
 
        if (inside) {
            contact.norm = (s.pos - closest_point).Norm();

            if (contact.norm.LenSq() == 0.0f) {
                contact.norm = (p.pos - s.pos).Norm();
            }

            contact.pen = s.rad + dist;
        }
        else {  
            contact.norm = (closest_point - s.pos).Norm();
            contact.pen = s.rad - dist;
        }
    }

    return contact;
} 

void PhysicsEngine::ResolveContact(
    Body& a,
    Body& b,
    const Contact& contact,
    float dt
) {
    float inv_m1 = a.is_grabbed ? 0.0f : a.inv_mass;
    float inv_m2 = b.is_grabbed ? 0.0f : b.inv_mass; 

    float inv_i1 = a.is_grabbed ? 0.0f : a.inv_moi;
    float inv_i2 = b.is_grabbed ? 0.0f : b.inv_moi;

    float total_inv_mass = inv_m1 + inv_m2;

    if (total_inv_mass <= 0.0f) {
        return;
    } 

    const float slop = 0.05f;
    const float correction_percent = 0.8f;

    float correction = std::max(contact.pen - slop, 0.0f)
                       / total_inv_mass * correction_percent;

    a.pos -= contact.norm * (correction * inv_m1);
    b.pos += contact.norm * (correction * inv_m2); 

    Vec2 ra = contact.pt - a.pos;
    Vec2 rb = contact.pt - b.pos;

    Vec2 vel_a = a.vel + Cross(a.ang_vel, ra);
    Vec2 vel_b = b.vel + Cross(b.ang_vel, rb);

    Vec2 rel_vel = vel_b - vel_a;
    float vel_norm = rel_vel.Dot(contact.norm);
 
    if (vel_norm > 0.0f) {
        return;
    }

    float restitution = std::min(a.elast, b.elast);

    float ra_cn = ra.Cross(contact.norm);
    float rb_cn = rb.Cross(contact.norm);

    float denominator = total_inv_mass 
        + (ra_cn * ra_cn) * inv_i1
        + (rb_cn * rb_cn) * inv_i2;

    float j = -(1.0f + restitution) * vel_norm / denominator;
    Vec2 impulse = contact.norm * j;

    a.ApplyImpulse(-impulse, ra);
    b.ApplyImpulse(impulse, rb);

    vel_a = a.vel + Cross(a.ang_vel, ra);
    vel_b = b.vel + Cross(b.ang_vel, rb);
    rel_vel = vel_b - vel_a; 

    Vec2 tangent = (
        rel_vel - contact.norm * rel_vel.Dot(contact.norm)
    ).Norm();

    if (tangent.LenSq() > 0.0f) {
        float ra_ct = ra.Cross(tangent);
        float rb_ct = rb.Cross(tangent);

        float tangent_denom = total_inv_mass
            + (ra_ct * ra_ct) * inv_i1
            + (rb_ct * rb_ct) * inv_i2; 

        float friction = std::max(
            0.0f,
            std::min((1.0f - obj_fric) * 15.0f, 1.0f)
        );

        float jt = -rel_vel.Dot(tangent) / tangent_denom;
        jt = std::max(-j * friction, std::min(jt, j * friction));

        Vec2 friction_impulse = tangent * jt; 

        a.ApplyImpulse(-friction_impulse, ra);
        b.ApplyImpulse(friction_impulse, rb);
    }
}

void PhysicsEngine::ResolveWalls(Body& b, float dt) {
    if (b.is_grabbed) {
        return;
    }

    float friction = std::max(
        0.0f,
        std::min((1.0f - wall_fric) * 15.0f, 1.0f)
    );

    auto ApplyWallHit = [&](const Vec2& normal, float penetration,
                            const Vec2& point) {
        b.pos += normal * penetration;

        Vec2 r = point - b.pos;  
        Vec2 point_vel = b.vel + Cross(b.ang_vel, r);

        float normal_vel = point_vel.Dot(normal);
 
        if (normal_vel < 0.0f) {
            float r_cn = r.Cross(normal);
            float denominator = b.inv_mass + (r_cn * r_cn) * b.inv_moi;

            float j = -(1.0f + b.elast) * normal_vel / denominator; 
            b.ApplyImpulse(normal * j, r); 

            point_vel = b.vel + Cross(b.ang_vel, r);

            Vec2 tangent = (
                point_vel - normal * point_vel.Dot(normal)
            ).Norm();

            if (tangent.LenSq() > 0.0f) {
                float r_ct = r.Cross(tangent);

                float tangent_denom = b.inv_mass
                    + (r_ct * r_ct) * b.inv_moi;

                float jt = std::max(
                    -j * friction,
                    std::min(-point_vel.Dot(tangent) / tangent_denom,
                             j * friction)
                );

                b.ApplyImpulse(tangent * jt, r);
            }
        }
    };

    if (b.GetType() == ShapeType::SPHERE) {
        auto& sphere = static_cast<Sphere&>(b);

        if (sphere.pos.x - sphere.rad < 0.0f) {
            ApplyWallHit(
                { 1.0f, 0.0f },
                sphere.rad - sphere.pos.x,
                { 0.0f, sphere.pos.y }
            );
        }

        if (sphere.pos.x + sphere.rad > bound_w) {
            ApplyWallHit(
                { -1.0f, 0.0f },
                sphere.pos.x + sphere.rad - bound_w,
                { static_cast<float>(bound_w), sphere.pos.y }
            );
        }

        if (sphere.pos.y - sphere.rad < 0.0f) {
            ApplyWallHit(
                { 0.0f, 1.0f },
                sphere.rad - sphere.pos.y,
                { sphere.pos.x, 0.0f }
            );
        }

        if (sphere.pos.y + sphere.rad > bound_h) {
            ApplyWallHit(
                { 0.0f, -1.0f },
                sphere.pos.y + sphere.rad - bound_h,
                { sphere.pos.x, static_cast<float>(bound_h) }
            );
        }
    }
    else {
        std::vector<Vec2> verts = static_cast<PolyBody&>(b).GetVerts();

        float min_x = 0.0f;
        float max_x = static_cast<float>(bound_w);
        float min_y = 0.0f;
        float max_y = static_cast<float>(bound_h);

        Vec2 left_hit, right_hit, top_hit, bottom_hit;

        for (const auto& vertex : verts) {
            if (vertex.x < min_x) {
                min_x = vertex.x;
                left_hit = vertex;
            }

            if (vertex.x > max_x) {
                max_x = vertex.x;
                right_hit = vertex;
            }

            if (vertex.y < min_y) {
                min_y = vertex.y;
                top_hit = vertex;
            }

            if (vertex.y > max_y) {
                max_y = vertex.y;
                bottom_hit = vertex;
            }
        }

        if (min_x < 0.0f) {
            ApplyWallHit({ 1.0f, 0.0f }, -min_x, left_hit);
        }

        if (max_x > bound_w) {
            ApplyWallHit(
                { -1.0f, 0.0f },
                max_x - bound_w,
                right_hit
            );
        }

        if (min_y < 0.0f) {
            ApplyWallHit({ 0.0f, 1.0f }, -min_y, top_hit);
        }

        if (max_y > bound_h) {

            ApplyWallHit(
                { 0.0f, -1.0f },
                max_y - bound_h,
                bottom_hit
            );

        }
    }
}