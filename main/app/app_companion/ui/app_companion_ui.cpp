#include "app_companion_ui.h"
#include <math.h>

#include "drivers/audio/D_speaker.h"

#ifdef __cplusplus

extern "C" void action_return_call(lv_event_t *e);

namespace f_app_companion
{
    static lv_obj_t *screen, *portrait, *title, *counter;
    static lv_timer_t *timer;
    static Emotion emotion = JOYEUX;
    static unsigned frame;
    static const char *names[] = {"Joyeux", "Amoureux", "Triste", "Endormi"};
    static const uint32_t AQUA = 0x35F4EA, PINK = 0xFF589C, BLUE = 0x36B8F5;

    static void stroke(lv_layer_t *layer, int x1, int y1, int x2, int y2,
                       int width, uint32_t color)
    {
        lv_draw_line_dsc_t d;
        lv_draw_line_dsc_init(&d);
        d.p1.x = x1; d.p1.y = y1; d.p2.x = x2; d.p2.y = y2;
        d.width = width;
        d.color = lv_color_hex(color);
        d.round_start = d.round_end = 1;
        lv_draw_line(layer, &d);
    }

    static void oval(lv_layer_t *layer, int x, int y, int w, int h, uint32_t color)
    {
        lv_draw_rect_dsc_t d;
        lv_draw_rect_dsc_init(&d);
        d.bg_color = lv_color_hex(color);
        d.bg_opa = LV_OPA_COVER;
        d.radius = LV_RADIUS_CIRCLE;
        lv_area_t area = {x, y, x + w - 1, y + h - 1};
        lv_draw_rect(layer, &d, &area);
    }

    // Quadratic curves built from short rounded segments; no bitmap assets.
    static void curve(lv_layer_t *layer, int x, int y, int w, int depth,
                      int width, uint32_t color)
    {
        int px = x, py = y;
        for (int i = 1; i <= 20; ++i)
        {
            int nx = x + w * i / 20;
            int ny = y + depth * i * (20 - i) / 100;
            stroke(layer, px, py, nx, ny, width, color);
            px = nx; py = ny;
        }
    }

    // Filled heart: horizontal scan lines of a classic parametric heart.
    static void heart(lv_layer_t *layer, int cx, int cy, int size)
    {
        int xs[48], ys[48];
        for (int i = 0; i < 48; ++i)
        {
            float t = 6.2831853f * i / 48;
            float s = sinf(t);
            xs[i] = cx + (int)(size * s * s * s);
            ys[i] = cy - (int)(size * (13*cosf(t)-5*cosf(2*t)-2*cosf(3*t)-cosf(4*t)) / 16);
        }
        for (int y = cy - size; y <= cy + size + 4; ++y)
        {
            int hits[48], count = 0;
            for (int i = 0; i < 48; ++i)
            {
                int j = (i + 1) % 48;
                if ((ys[i] <= y && ys[j] > y) || (ys[j] <= y && ys[i] > y))
                    hits[count++] = xs[i] + (y-ys[i])*(xs[j]-xs[i])/(ys[j]-ys[i]);
            }
            for (int i = 1; i < count; ++i)
                for (int j = i; j > 0 && hits[j] < hits[j-1]; --j)
                { int tmp = hits[j]; hits[j] = hits[j-1]; hits[j-1] = tmp; }
            for (int i = 0; i + 1 < count; i += 2)
                stroke(layer, hits[i], y, hits[i+1], y, 2, PINK);
        }
    }

    static void draw(lv_event_t *e)
    {
        lv_layer_t *layer = lv_event_get_layer(e);
        lv_area_t a;
        lv_obj_get_coords(portrait, &a);
        unsigned t = frame % 100;
        int wave = t < 50 ? (int)t : 100 - (int)t;
        int x = a.x1, y = a.y1 + 16;
        if (emotion == JOYEUX) y -= wave / 6;
        if (emotion == AMOUREUX) y -= wave / 12;
        if (emotion == ENDORMI) y += wave / 16;
        const bool blink = t >= 91 && t <= 94;
        for (int i = 0; i < 2; ++i)
        {
            int ex = x + 24 + 138*i;
            if (blink && emotion != ENDORMI)
                stroke(layer, ex, y+56, ex+64, y+56, 9, AQUA);
            else if (emotion == AMOUREUX)
                heart(layer, ex+32, y+49, 34 + wave/25);
            else if (emotion == JOYEUX)
                curve(layer, ex, y+65, 64, -32, 16, AQUA);
            else if (emotion == TRISTE)
            {
                // Rounded drooping eye, with a dark diagonal upper lid.
                oval(layer, ex, y+36, 64, 49, AQUA);
                lv_draw_triangle_dsc_t d;
                lv_draw_triangle_dsc_init(&d);
                d.color = lv_color_hex(0x060D21);
                d.p[0] = {(lv_value_precise_t)(ex-3), (lv_value_precise_t)(y+33)};
                d.p[1] = {(lv_value_precise_t)(ex+67), (lv_value_precise_t)(y+33)};
                d.p[2] = {(lv_value_precise_t)(i == 0 ? ex-3 : ex+67), (lv_value_precise_t)(y+58)};
                lv_draw_triangle(layer, &d);
            }
            else curve(layer, ex, y+48, 64, 19, 13, AQUA);
            // Reference de chaque joue : sous le bord exterieur de son oeil.
            const int cheek_x = ex + (i == 0 ? 0 : 48);
            const int cheek_y = y + 97;
            stroke(layer, cheek_x, cheek_y, cheek_x + 17, cheek_y, 10, PINK);
        }

        if (emotion == JOYEUX)
        {
            // Filled half-disc smile.
            for (int row = 0; row < 25; ++row)
            {
                int half = (int)sqrtf((float)(25*25-row*row));
                stroke(layer, x+125-half, y+105+row, x+125+half, y+105+row, 2, PINK);
            }
        }
        else if (emotion == AMOUREUX)
        {
            curve(layer, x+106, y+108, 40, 17, 9, AQUA);
        } 
        else if (emotion == TRISTE)
        {
            curve(layer, x+106, y+131, 40, -18, 9, AQUA);
            int ty = y+91+(int)(t%50)/3;
            oval(layer, x+204, ty+8, 15, 21, BLUE);
            stroke(layer, x+211, ty+2, x+211, ty+13, 7, BLUE);
        }
        else
        {
            oval(layer, x+118, y+108, 17, 20, PINK);
            int zy = y+8-wave/8;
            stroke(layer, x+217, zy, x+232, zy, 4, AQUA);
            stroke(layer, x+232, zy, x+217, zy+18, 4, AQUA);
            stroke(layer, x+217, zy+18, x+232, zy+18, 4, AQUA);
        }
    }

    static void animate(lv_timer_t *)
    {
        if (screen && lv_screen_active() == screen)
        {
            ++frame;
            lv_obj_invalidate(portrait);
        }
    }

    void set_emotion(Emotion value)
    {
        if (value < JOYEUX || value >= EMOTION_COUNT) return;
        emotion = value;
        frame = 0;
        if (!screen) return;
        lv_label_set_text(title, names[emotion]);
        lv_label_set_text_fmt(counter, "%u / 4", (unsigned)emotion + 1);
        lv_obj_invalidate(portrait);

        switch ( value)
        {
            case JOYEUX:
                play_audio("/sounds/surprise.wav");
                break;
            case AMOUREUX:
                play_audio("/sounds/robot_blip.wav");
                break;
            default:
                break;
        }
    }

    Emotion get_emotion() { return emotion; }

    void ui_tick() {}
    
    static void next(lv_event_t *)
    {
        set_emotion((Emotion)((emotion + 1) % EMOTION_COUNT));
    }
    static void lifecycle(lv_event_t *e)
    {
        lv_event_code_t code = lv_event_get_code(e);
        if (code == LV_EVENT_SCREEN_LOADED && timer) lv_timer_resume(timer);
        if (code == LV_EVENT_SCREEN_UNLOADED && timer) lv_timer_pause(timer);
        if (code == LV_EVENT_DELETE)
        {
            if (timer) lv_timer_delete(timer);
            timer = nullptr; screen = nullptr; portrait = nullptr;
        }
    }
    static lv_obj_t *label(lv_obj_t *parent, const char *s, int y)
    {
        lv_obj_t *o = lv_label_create(parent);
        lv_label_set_text(o, s);
        lv_obj_align(o, LV_ALIGN_TOP_MID, 0, y);
        return o;
    }
    void app_companion_ui_init()
    {
        if (!screen)
        {
            screen = lv_obj_create(nullptr);
            lv_obj_set_size(screen, 360, 360);
            lv_obj_set_style_bg_color(screen, lv_color_hex(0x060D21), 0);
            lv_obj_set_style_text_color(screen, lv_color_hex(0xF5F7FF), 0);
            lv_obj_set_style_pad_all(screen, 0, 0);
            lv_obj_add_flag(screen, LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_scroll_dir(screen, LV_DIR_VER);
            lv_obj_add_event_cb(screen, lifecycle, LV_EVENT_ALL, nullptr);
            label(screen, "app_companion", 18);
            title = label(screen, "", 47);
            portrait = lv_obj_create(screen);
            lv_obj_remove_style_all(portrait);
            lv_obj_set_pos(portrait, 53, 77);
            lv_obj_set_size(portrait, 254, 175);
            lv_obj_remove_flag(portrait, LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_remove_flag(portrait, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_add_event_cb(portrait, draw, LV_EVENT_DRAW_MAIN, nullptr);
            // Pas de phrase sous le visage.
            lv_obj_t *button = lv_button_create(screen);
            lv_obj_set_size(button, 224, 44);
            lv_obj_align(button, LV_ALIGN_TOP_MID, 0, 274);
            lv_obj_set_style_radius(button, 22, 0);
            lv_obj_set_style_bg_color(button, lv_color_hex(AQUA), 0);
            lv_obj_set_style_text_color(button, lv_color_hex(0x060D21), 0);
            lv_obj_add_event_cb(button, next, LV_EVENT_CLICKED, nullptr);
            lv_obj_center(label(button, "Changer d'emotion", 0));
            counter = label(screen, "", 332);
            lv_obj_t *back = lv_button_create(screen);
            lv_obj_set_pos(back, 0, 360);
            lv_obj_set_size(back, 360, 47);
            lv_obj_set_style_bg_color(back, lv_color_hex(0xD05C6D), 0);
            lv_obj_add_event_cb(back, action_return_call, LV_EVENT_RELEASED, nullptr);
            lv_obj_center(label(back, "RETURN", 0));
            timer = lv_timer_create(animate, 40, nullptr);
            lv_timer_pause(timer);
        }
        lv_obj_scroll_to_y(screen, 0, LV_ANIM_OFF);
        lv_screen_load(screen);
        set_emotion(emotion);
        lv_timer_resume(timer);
    }
}
#endif // __cplusplus
