#include "main.h"
#include "stm32_ub_vga_screen.h"
#include "math.h"
#include <stdlib.h>
#include <sys/_intsup.h>

#include "Font.h"
#include "Font_Arial.h"
#include "Font_Pirata.h"


static const Font *fonts[] = { &font_arial, &font_pirata};
#define NUM_FONTS (sizeof(fonts) / sizeof(fonts[0]))

static const Font *find_font(const char *name)
{
    for (unsigned i = 0; i < NUM_FONTS; i++)
        if (strcmp(fonts[i]->name, name) == 0)
            return fonts[i];
    return fonts[0];   // standaard font
}

int API_draw_text(int x_lup, int y_lup, int color, char *text,
                  char *fontname, int fontsize, int fontstyle, int reserved)
{
    const Font *f = find_font(fontname);
    int x = x_lup;

    for (int i = 0; text[i] != '\0'; i++)
    {
        unsigned char c = (unsigned char)text[i];
        if (c < f->first_char || c > f->last_char) c = ' ';
        int index = c - f->first_char;

        for (int rij = 0; rij < f->height; rij++)
        {
            uint32_t bits = f->data[index * f->height + rij];   // plat indexeren
            for (int col = 0; col < f->width[index]; col++)
            {
                int xp = x + col;
                int yp = y_lup + rij;
                if ((bits & (0x80000000u >> col)) &&
                    xp >= 0 && xp < VGA_DISPLAY_X &&
                    yp >= 0 && yp < VGA_DISPLAY_Y)
                {
                    UB_VGA_SetPixel(xp, yp, color);
                }
            }
        }
        x += f->width[index];
    }
    return 0;
}

void API_draw_line(int x_1, int y_1, int x_2, int y_2, int color, int weight, int reserved)
{
    int temp;

    if (weight < 1) weight = 1;
    weight |= 1;                
    int offset = weight / 2;    

    int dx = abs(x_2 - x_1);
    int dy = abs(y_2 - y_1);

    if (dx >= dy)
    {
        if (x_2 < x_1)          
        {
            temp = x_1; x_1 = x_2; x_2 = temp;
            temp = y_1; y_1 = y_2; y_2 = temp;
        }

        float rc = (dx == 0) ? 0.0f : (float)(y_2 - y_1) / (x_2 - x_1);
        float yFloat = y_1;

        for (int xp = x_1; xp <= x_2; xp++)
        {
            int yp = (int)lroundf(yFloat);
            for (int i = -offset; i <= offset; i++)
                UB_VGA_SetPixel(xp, yp + i, color);
            yFloat += rc;
        }
    }
    else
    {
        if (y_2 < y_1)
        {
            temp = x_1; x_1 = x_2; x_2 = temp;
            temp = y_1; y_1 = y_2; y_2 = temp;
        }

        float rc = (float)(x_2 - x_1) / (y_2 - y_1);
        float xFloat = x_1;

        for (int yp = y_1; yp <= y_2; yp++)
        {
            int xp = (int)lroundf(xFloat);
            for (int i = -offset; i <= offset; i++)
                UB_VGA_SetPixel(xp + i, yp, color);
            xFloat += rc;
        }
    }
}

int API_draw_rectangle(int x, int y, int width, int height, int color, int filled, int reserved, int reserved1)
{
    int x_links = x - width / 2;
    int y_boven = y - height / 2;
    int x_rechts = x_links + width - 1;
    int y_onder = y_boven + height - 1;

    if (filled)
    {
        for (int rij = y_boven + 1; rij <= y_onder - 1; rij++)
            API_draw_line(x_links + 1, rij, x_rechts - 1, rij, color, 1, 0);

        API_draw_line(x_links - reserved / 2,  y_boven, x_rechts + reserved / 2, y_boven, reserved1, reserved, 0);   /* boven  */
        API_draw_line(x_links - reserved / 2,  y_onder, x_rechts + reserved / 2, y_onder, reserved1, reserved, 0);   /* onder  */
        API_draw_line(x_links,  y_boven, x_links,  y_onder, reserved1, reserved, 0);   /* links  */
        API_draw_line(x_rechts, y_boven, x_rechts, y_onder, reserved1, reserved, 0);   /* rechts */
    }
    else

    {
        API_draw_line(x_links,  y_boven, x_rechts, y_boven, color, 1, 0);   /* boven  */
        API_draw_line(x_links,  y_onder, x_rechts, y_onder, color, 1, 0);   /* onder  */
        API_draw_line(x_links,  y_boven, x_links,  y_onder, color, 1, 0);   /* links  */
        API_draw_line(x_rechts, y_boven, x_rechts, y_onder, color, 1, 0);   /* rechts */
    }
}

int API_draw_bitmap(int x_lup, int y_lup, int bm_nr)
{

}

int API_clearscreen(int color)
{
    UB_VGA_FillScreen(color);
}

int API_wait(int msecs)
{

}

int API_repeat_commands(int nr_previous_commands, int iterations, int reserved)
{

}

int API_draw_circle(int x, int y, int radius, int color, int reserved)
{
    int x_begin = 0;
    float y_begin = -radius;
    float p = -radius + 0.25;

    while (x_begin < -y_begin)
    {
        if (p > 0)
        {
            y_begin++;
            p += 2*(x_begin + y_begin) + 1;
        }
        else
        {
            p += 2*x_begin + 1;
        }

        if (reserved)
        {
            API_draw_line(x - x_begin, y + y_begin, x + x_begin, y + y_begin, color, 1, 0);
            API_draw_line(x - x_begin, y - y_begin, x + x_begin, y - y_begin, color, 1, 0);
            API_draw_line(x + y_begin, y + x_begin, x - y_begin, y + x_begin, color, 1, 0);
            API_draw_line(x + y_begin, y - x_begin, x - y_begin, y - x_begin, color, 1, 0);
        }

        UB_VGA_SetPixel(x + x_begin, y + y_begin, color);
        UB_VGA_SetPixel(x - x_begin, y + y_begin, color);
        UB_VGA_SetPixel(x + x_begin, y - y_begin, color);
        UB_VGA_SetPixel(x - x_begin, y - y_begin, color);
        UB_VGA_SetPixel(x + y_begin, y + x_begin, color);
        UB_VGA_SetPixel(x - y_begin, y + x_begin, color);
        UB_VGA_SetPixel(x + y_begin, y - x_begin, color);
        UB_VGA_SetPixel(x - y_begin, y - x_begin, color);

        x_begin++;
    }
}

int API_draw_figure(int x_1, int y_1, int x_2, int y_2, int x_3, int y_3, int x_4, int y_4, int x_5, int y_5, int color, int reserved)
{
    
}