#include <raylib-cpp.hpp>
#include "shapes.hpp"
#include "PhyEng.hpp"
#include <vector>
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <algorithm>

struct InputBuffers {
    char px[16] = "400", py[16] = "100";
    char vx[16] = "200", vy[16] = "150";
    char ax[16] = "0",   ay[16] = "0";
    char ang[16] = "0",  avel[16] = "0";
    char mass[16] = "50";
    char elas[16] = "0.8";
    char dim1[16] = "25";
    char dim2[16] = "50";
};

void HandleTextEntry(int active_id, int target_id, char* buf, size_t max_len) {
    if (active_id != target_id) {
        return;
    }

    int key = GetCharPressed();
    while (key > 0) {
        size_t len = std::strlen(buf);
        bool ok = (key >= '0' && key <= '9')
               || (key == '.' && std::strchr(buf, '.') == nullptr)
               || (key == '-' && len == 0);

        if (ok && len < max_len) {
            buf[len] = (char)key;
            buf[len + 1] = '\0';
        }
        key = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE)) {
        size_t len = std::strlen(buf);
        if (len > 0) {
            buf[len - 1] = '\0';
        }
    }
}

bool IsValidNumber(const char* buf) {
    if (buf[0] == '\0') {
        return false;
    }
    return std::strcmp(buf, "-") != 0
        && std::strcmp(buf, ".") != 0
        && std::strcmp(buf, "-.") != 0;
}

void GetFieldArrays(ShapeType type, InputBuffers& in, const char* lbls[12], char* bufs[12]) {
    const char* base_lbls[10] = {
        "Pos X:", "Pos Y:", "Vel X:", "Vel Y:", "Acc X:",
        "Acc Y:", "Angle (deg):", "AngVel (d/s):", "Mass:", "Elasticity:"
    };

    char* base_bufs[10] = {
        in.px, in.py, in.vx, in.vy, in.ax,
        in.ay, in.ang, in.avel, in.mass, in.elas
    };

    for (int i = 0; i < 10; ++i) {
        lbls[i] = base_lbls[i];
        bufs[i] = base_bufs[i];
    }

    lbls[10] = (type == ShapeType::BOX) ? "Width:" : "Radius:";
    lbls[11] = (type == ShapeType::BOX) ? "Height:" : "Sides:";
    bufs[10] = in.dim1;
    bufs[11] = in.dim2;
}

void LoadBodyField(const Body& obj, int idx, char* dst, size_t dst_sz) {
    switch (idx) {
        case 0:  std::snprintf(dst, dst_sz, "%.2f", obj.pos.x); break;
        case 1:  std::snprintf(dst, dst_sz, "%.2f", obj.pos.y); break;
        case 2:  std::snprintf(dst, dst_sz, "%.2f", obj.vel.x); break;
        case 3:  std::snprintf(dst, dst_sz, "%.2f", obj.vel.y); break;
        case 4:  std::snprintf(dst, dst_sz, "%.2f", obj.def_acc.x); break;
        case 5:  std::snprintf(dst, dst_sz, "%.2f", obj.def_acc.y); break;
        case 6:  std::snprintf(dst, dst_sz, "%.1f", obj.ang * RAD2DEG); break;
        case 7:  std::snprintf(dst, dst_sz, "%.1f", obj.ang_vel * RAD2DEG); break;
        case 8:  std::snprintf(dst, dst_sz, "%.2f", obj.mass); break;
        case 9:  std::snprintf(dst, dst_sz, "%.2f", obj.elast); break;
        case 10:
            if (obj.GetType() == ShapeType::SPHERE) {
                std::snprintf(dst, dst_sz, "%.2f", ((const Sphere&)obj).rad);
            }
            else if (obj.GetType() == ShapeType::BOX) {
                std::snprintf(dst, dst_sz, "%.2f", ((const Box&)obj).w);
            }
            else {
                std::snprintf(dst, dst_sz, "%.2f", ((const Polygon&)obj).rad);
            }
            break;
        case 11:
            if (obj.GetType() == ShapeType::BOX) {
                std::snprintf(dst, dst_sz, "%.2f", ((const Box&)obj).h);
            }
            else if (obj.GetType() == ShapeType::POLY) {
                std::snprintf(dst, dst_sz, "%d", ((const Polygon&)obj).sides);
            }
            break;
    }
}

void ApplyBodyField(Body& obj, int idx, const char* src) {
    if (!IsValidNumber(src)) {
        return;
    }

    float val = (float)std::atof(src);

    switch (idx) {
        case 0:  obj.pos.x = val; break;
        case 1:  obj.pos.y = val; break;
        case 2:  obj.vel.x = val; break;
        case 3:  obj.vel.y = val; break;
        case 4:  obj.def_acc.x = val; break;
        case 5:  obj.def_acc.y = val; break;
        case 6:  obj.ang = val * DEG2RAD; break;
        case 7:  obj.ang_vel = val * DEG2RAD; break;
        case 8:  obj.SetMass(std::max(0.01f, val)); break;
        case 9:  obj.elast = std::max(0.0f, std::min(1.0f, val)); break;
        case 10:
            val = std::max(5.0f, val);
            if (obj.GetType() == ShapeType::SPHERE) {
                ((Sphere&)obj).rad = val;
            }
            else if (obj.GetType() == ShapeType::BOX) {
                ((Box&)obj).w = val;
            }
            else {
                ((Polygon&)obj).rad = val;
            }
            obj.CalcInertia();
            break;
        case 11:
            if (obj.GetType() == ShapeType::BOX) {
                ((Box&)obj).h = std::max(5.0f, val);
            }
            else if (obj.GetType() == ShapeType::POLY) {
                ((Polygon&)obj).sides = std::max(3, (int)val);
            }
            obj.CalcInertia();
            break;
    }
}

void DrawInputRow(int sim_w, int y, const char* label, const char* text, bool focused) {
    raylib::Rectangle box(sim_w + 210, y, 120, 22);
    DrawText(label, sim_w + 20, y + 4, 14, DARKGRAY);
    box.Draw(focused ? raylib::Color::White() : raylib::Color::LightGray());
    box.DrawLines(raylib::Color::DarkGray());
    DrawText(text, (int)box.x + 8, y + 4, 14, BLACK);
}

void DeselectBody(std::vector<Body*>& bodies, int& sel_idx) {
    if (sel_idx >= 0 && sel_idx < (int)bodies.size()) {
        bodies[sel_idx]->is_sel = false;
    }
    sel_idx = -1;
}

void FreeBodies(std::vector<Body*>& bodies) {
    for (Body* b : bodies) {
        delete b;
    }
    bodies.clear();
}

int main() {
    int win_w = 1200;
    int win_h = 800;
    const int panel_w = 350;

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    raylib::Window win(win_w, win_h, "Mechanics Engine");
    win.SetTargetFPS(60);
    SetExitKey(KEY_NULL);

    PhysicsEngine sim(win_w - panel_w, win_h);
    std::vector<Body*> bodies;
    InputBuffers in;

    char in_grav[16]  = "9.8";
    char in_drag[16]  = "0.01";
    char in_ofric[16] = "0.99";
    char in_wfric[16] = "0.95";

    int focus_id = -1;
    const float fixed_dt = 1.0f / 120.0f;
    float accum = 0.0f;
    int grab_idx = -1;
    int sel_idx = -1;
    bool paused = false;
    int active_tab = 0;
    int scroll_off = 0;
    ShapeType spawn_type = ShapeType::SPHERE;
    Vec2 prev_mouse = raylib::Mouse::GetPosition();

    while (!win.ShouldClose()) {
        float frame_dt = std::min(win.GetFrameTime(), 0.25f);
        int cur_w = win.GetWidth();
        int cur_h = win.GetHeight();
        int sim_w = cur_w - panel_w;

        sim.bound_w = sim_w;
        sim.bound_h = cur_h;

        Vec2 mouse = raylib::Mouse::GetPosition();
        Vec2 mouse_delta = mouse - prev_mouse;
        bool clicked = raylib::Mouse::IsButtonPressed(MOUSE_BUTTON_LEFT);
        bool down = raylib::Mouse::IsButtonDown(MOUSE_BUTTON_LEFT);

        if (clicked || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
            focus_id = -1;
        }

        if (IsKeyPressed(KEY_ESCAPE)) {
            if (focus_id != -1) {
                focus_id = -1;
            }
            else if (sel_idx != -1) {
                DeselectBody(bodies, sel_idx);
            }
        }

        if (clicked && mouse.x < sim_w) {
            bool hit = false;
            for (int i = (int)bodies.size() - 1; i >= 0; --i) {
                if (bodies[i]->CheckPoint(mouse)) {
                    grab_idx = i;
                    bodies[i]->is_grabbed = true;
                    DeselectBody(bodies, sel_idx);
                    sel_idx = i;
                    bodies[i]->is_sel = true;
                    active_tab = 1;
                    hit = true;
                    break;
                }
            }
            if (!hit) {
                DeselectBody(bodies, sel_idx);
            }
        }

        if (grab_idx >= 0 && grab_idx < (int)bodies.size()) {
            if (down) {
                bodies[grab_idx]->pos = mouse;
                bodies[grab_idx]->ang_vel = 0.0f;
                if (!paused && frame_dt > 0.0f) {
                    bodies[grab_idx]->vel = mouse_delta / frame_dt;
                }
                else {
                    bodies[grab_idx]->vel = Vec2(0.0f, 0.0f);
                }
            }
            else {
                bodies[grab_idx]->is_grabbed = false;
                grab_idx = -1;
            }
        }
        else {
            grab_idx = -1;
        }
        prev_mouse = mouse;

        raylib::Rectangle btn_pause(sim_w + 20, 15, 100, 28);
        raylib::Rectangle btn_full(sim_w + 130, 15, 100, 28);
        raylib::Rectangle btn_clear(sim_w + 20, cur_h - 48, 310, 32);

        if (clicked && btn_pause.CheckCollision(mouse)) {
            paused = !paused;
        }
        if (clicked && btn_full.CheckCollision(mouse)) {
            win.ToggleFullscreen();
        }
        if (clicked && btn_clear.CheckCollision(mouse)) {
            FreeBodies(bodies);
            sel_idx = -1;
            grab_idx = -1;
            scroll_off = 0;
        }
        char* glob_bufs[4] = { in_grav, in_drag, in_ofric, in_wfric };
        float* glob_refs[4] = { &sim.grav_str, &sim.air_drag, &sim.obj_fric, &sim.wall_fric };
        for (int i = 0; i < 4; ++i) {
            raylib::Rectangle box(sim_w + 210, 52 + i * 26, 120, 22);
            if (clicked && box.CheckCollision(mouse)) {
                focus_id = 100 + i;
            }
            HandleTextEntry(focus_id, 100 + i, glob_bufs[i], 15);
            if (IsValidNumber(glob_bufs[i])) {
                float val = (float)std::atof(glob_bufs[i]);
                *glob_refs[i] = (i == 0) ? val : std::max(0.0f, val);
            }
        }

        raylib::Rectangle tab_spawn(sim_w + 20, 162, 150, 24);
        raylib::Rectangle tab_list(sim_w + 180, 162, 150, 24);
        if (clicked && tab_spawn.CheckCollision(mouse)) {
            active_tab = 0;
            DeselectBody(bodies, sel_idx);
        }
        if (clicked && tab_list.CheckCollision(mouse)) {
            active_tab = 1;
        }

        if (active_tab == 0) {
            raylib::Rectangle shp_btns[3] = {
                { (float)sim_w + 20,  194, 98, 24 },
                { (float)sim_w + 126, 194, 98, 24 },
                { (float)sim_w + 232, 194, 98, 24 }
            };
            if (clicked && shp_btns[0].CheckCollision(mouse)) {
                spawn_type = ShapeType::SPHERE;
                std::strcpy(in.dim1, "25");
            }
            if (clicked && shp_btns[1].CheckCollision(mouse)) {
                spawn_type = ShapeType::BOX;
                std::strcpy(in.dim1, "60");
                std::strcpy(in.dim2, "40");
            }
            if (clicked && shp_btns[2].CheckCollision(mouse)) {
                spawn_type = ShapeType::POLY;
                std::strcpy(in.dim1, "30");
                std::strcpy(in.dim2, "5");
            }

            const char* lbls[12];
            char* bufs[12];
            GetFieldArrays(spawn_type, in, lbls, bufs);
            int field_cnt = (spawn_type == ShapeType::SPHERE) ? 11 : 12;

            for (int i = 0; i < field_cnt; ++i) {
                raylib::Rectangle box(sim_w + 210, 226 + i * 26, 120, 22);
                if (clicked && box.CheckCollision(mouse)) {
                    focus_id = 200 + i;
                }
                HandleTextEntry(focus_id, 200 + i, bufs[i], 15);
            }

            raylib::Rectangle btn_add(sim_w + 20, 545, 310, 30);
            if (clicked && btn_add.CheckCollision(mouse)) {
                raylib::Color col(GetRandomValue(50, 240), GetRandomValue(50, 240), GetRandomValue(50, 240));
                Vec2 p((float)std::atof(in.px), (float)std::atof(in.py));
                Vec2 v((float)std::atof(in.vx), (float)std::atof(in.vy));
                Vec2 a((float)std::atof(in.ax), (float)std::atof(in.ay));
                float ang_rad  = (float)std::atof(in.ang) * DEG2RAD;
                float avel_rad = (float)std::atof(in.avel) * DEG2RAD;
                float m  = std::max(0.01f, (float)std::atof(in.mass));
                float e  = std::max(0.0f, std::min(1.0f, (float)std::atof(in.elas)));
                float d1 = std::max(5.0f, (float)std::atof(in.dim1));
                float d2 = (float)std::atof(in.dim2);

                Body* nb = nullptr;
                if (spawn_type == ShapeType::SPHERE) {
                    nb = new Sphere(p, v, a, d1, m, e, col);
                }
                else if (spawn_type == ShapeType::BOX) {
                    nb = new Box(p, v, a, d1, std::max(5.0f, d2), m, e, col);
                }
                else {
                    nb = new Polygon(p, v, a, d1, std::max(3, (int)d2), m, e, col);
                }
                nb->ang = ang_rad;
                nb->ang_vel = avel_rad;
                bodies.push_back(nb);
            }
        }
        else {
            if (sel_idx >= 0 && sel_idx < (int)bodies.size()) {
                Body& obj = *bodies[sel_idx];
                raylib::Rectangle btn_back(sim_w + 20,  194, 76,  26);
                raylib::Rectangle btn_copy(sim_w + 104, 194, 108, 26);
                raylib::Rectangle btn_del(sim_w + 220,  194, 110, 26);

                if (clicked && btn_back.CheckCollision(mouse)) {

                    DeselectBody(bodies, sel_idx);
                    focus_id = -1;

                }
                else if (clicked && btn_copy.CheckCollision(mouse)) {
                    
                    Body* copy = obj.Clone();

                    copy->pos.x += 20.0f;
                    copy->pos.y += 20.0f;
                    obj.is_sel = false;
                    copy->is_sel = true;
                    bodies.push_back(copy);
                    sel_idx = (int)bodies.size() - 1;
                }
                else if (clicked && btn_del.CheckCollision(mouse)) {
                    delete bodies[sel_idx];
                    bodies.erase(bodies.begin() + sel_idx);
                    sel_idx = -1;
                    grab_idx = -1;
                }

                if (sel_idx != -1) {
                    Body& cur_obj = *bodies[sel_idx];
                    const char* lbls[12];
                    char* bufs[12];
                    GetFieldArrays(cur_obj.GetType(), in, lbls, bufs);
                    int field_cnt = (cur_obj.GetType() == ShapeType::SPHERE) ? 11 : 12;

                    for (int i = 0; i < field_cnt; ++i) {
                        raylib::Rectangle box(sim_w + 210, 228 + i * 26, 120, 22);
                        if (clicked && box.CheckCollision(mouse)) {
                            focus_id = 300 + i;
                            LoadBodyField(cur_obj, i, bufs[i], 16);
                        }
                        HandleTextEntry(focus_id, 300 + i, bufs[i], 15);
                        if (focus_id == 300 + i) {

                            ApplyBodyField(cur_obj, i, bufs[i]);
                        }

                    }
                }
            }
            else {
                float wheel = GetMouseWheelMove();
                if (wheel > 0.0f) {

                    scroll_off--;

                }
                if (wheel < 0.0f) {

                    scroll_off++;

                }
                scroll_off = std::max(0, std::min(scroll_off, std::max(0, (int)bodies.size() - 10)));

                for (int i = 0; i < 10; ++i) {
                    int idx = scroll_off + i;
                    if (idx >= (int)bodies.size()) {

                        break;

                    }
                    raylib::Rectangle item(sim_w + 20, 198 + i * 33, 310, 28);
                    if (clicked && item.CheckCollision(mouse)) {

                        DeselectBody(bodies, sel_idx);
                        sel_idx = idx;
                        bodies[idx]->is_sel = true;

                    }
                }
            }
        }

        if (!paused) {

            accum += frame_dt;
            while (accum >= fixed_dt) {

                sim.StepSim(bodies, fixed_dt);
                accum -= fixed_dt;

            }

        }

        win.BeginDrawing();
        win.ClearBackground(raylib::Color::RayWhite());

        DrawLine(sim_w, 0, sim_w, cur_h, LIGHTGRAY);

        for (const Body* b : bodies) {

            b->Draw();

        }

        raylib::Rectangle panel_bg(sim_w, 0, panel_w, cur_h);
        panel_bg.Draw(raylib::Color::LightGray().Fade(0.3f));

        btn_pause.Draw(paused ? raylib::Color::Orange() : raylib::Color::DarkBlue());
        DrawText(paused ? "RESUME" : "PAUSE", (int)btn_pause.x + 20, (int)btn_pause.y + 7, 14, WHITE);

        btn_full.Draw(raylib::Color::DarkGray());
        DrawText("FULLSCR", (int)btn_full.x + 15, (int)btn_full.y + 7, 14, WHITE);

        const char* glob_lbls[4] = { 

            "Gravity (m/s^2):", "Air Drag:", "Object Friction:", "Wall Friction:" 
        
        };
        for (int i = 0; i < 4; ++i) {

            DrawInputRow(sim_w, 52 + i * 26, glob_lbls[i], glob_bufs[i], focus_id == 100 + i);
        
        }

        tab_spawn.Draw(active_tab == 0 ? raylib::Color::DarkGray() : raylib::Color::LightGray());
        DrawText("ADD SHAPE", (int)tab_spawn.x + 38, (int)tab_spawn.y + 6, 12, active_tab == 0 ? WHITE : BLACK);

        tab_list.Draw(active_tab == 1 ? raylib::Color::DarkGray() : raylib::Color::LightGray());
        DrawText("OBJECT MENU", (int)tab_list.x + 35, (int)tab_list.y + 6, 12, active_tab == 1 ? WHITE : BLACK);

        if (active_tab == 0) {
            const char* shp_names[3] = { "SPHERE", "BOX", "POLY" };
            for (int i = 0; i < 3; ++i) {

                raylib::Rectangle sb(sim_w + 20 + i * 106, 194, 98, 24);
                bool active = ((int)spawn_type == i);
                sb.Draw(active ? raylib::Color::DarkBlue() : raylib::Color::LightGray());
                DrawText(shp_names[i], (int)sb.x + 22, (int)sb.y + 6, 12, active ? WHITE : BLACK);
            
            }

            const char* lbls[12];
            char* bufs[12];
            GetFieldArrays(spawn_type, in, lbls, bufs);
            int field_cnt = (spawn_type == ShapeType::SPHERE) ? 11 : 12;

            for (int i = 0; i < field_cnt; ++i) {

                DrawInputRow(sim_w, 226 + i * 26, lbls[i], bufs[i], focus_id == 200 + i);
            
            }

            raylib::Rectangle btn_add(sim_w + 20, 545, 310, 30);
            btn_add.Draw(raylib::Color::Maroon());
            DrawText("SPAWN OBJECT", (int)btn_add.x + 95, (int)btn_add.y + 8, 14, WHITE);
        
        }
        else {

            if (sel_idx >= 0 && sel_idx < (int)bodies.size()) {

                Body& obj = *bodies[sel_idx];

                raylib::Rectangle btn_back(sim_w + 20,  194, 76,  26);
                raylib::Rectangle btn_copy(sim_w + 104, 194, 108, 26);
                raylib::Rectangle btn_del(sim_w + 220,  194, 110, 26);

                btn_back.Draw(raylib::Color::DarkGray());
                DrawText("<- BACK", (int)btn_back.x + 12, (int)btn_back.y + 6, 13, WHITE);
                btn_copy.Draw(raylib::Color::DarkBlue());
                DrawText("COPY OBJ", (int)btn_copy.x + 20, (int)btn_copy.y + 6, 13, WHITE);
                btn_del.Draw(raylib::Color::Red());
                DrawText("DELETE OBJ", (int)btn_del.x + 14, (int)btn_del.y + 6, 13, WHITE);

                const char* lbls[12];
                char* bufs[12];

                GetFieldArrays(obj.GetType(), in, lbls, bufs);
                int field_cnt = (obj.GetType() == ShapeType::SPHERE) ? 11 : 12;

                for (int i = 0; i < field_cnt; ++i) {
                    char fmt[32];
                    const char* disp = bufs[i];
                    if (focus_id != 300 + i) {
                        LoadBodyField(obj, i, fmt, sizeof(fmt));
                        disp = fmt;
                    }
                    DrawInputRow(sim_w, 228 + i * 26, lbls[i], disp, focus_id == 300 + i);
                }
            }
            else {

                for (int i = 0; i < 10; ++i) {

                    int idx = scroll_off + i;
                    if (idx >= (int)bodies.size()) {
                        break;
                    }

                    raylib::Rectangle item(sim_w + 20, 198 + i * 33, 310, 28);
                    item.Draw(raylib::Color::White());
                    item.DrawLines(raylib::Color::DarkGray());
                    DrawRectangle((int)item.x + 5, (int)item.y + 5, 18, 18, bodies[idx]->col);
                    DrawText(bodies[idx]->GetLabel().c_str(), (int)item.x + 35, (int)item.y + 7, 14, DARKGRAY);
                
                }

            }

        }

        btn_clear.Draw(raylib::Color::Red());

        DrawText("CLEAR ALL OBJECTS", (int)btn_clear.x + 80, (int)btn_clear.y + 8, 16, WHITE);
        
        DrawFPS(10, 10);

        win.EndDrawing();

    }

    FreeBodies(bodies);

    return 0;

}