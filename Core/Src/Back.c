#include "main.h"
#include "stm32_ub_vga_screen.h"
#include "math.h"
#include <stdlib.h>
#include <sys/_intsup.h>

// Functie voor het invoegen van teskt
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
    float yFloat = y_1;
    float xFloat = x_1;
    int xp, yp;
    int temp;
    int offset = weight/2;

    if (x_2 < x_1)
    {
        temp = x_1;
        x_1 = x_2;
        x_2 = temp;
    }

    if (y_2 < y_1)
    {
        temp = y_1;
        y_1 = y_2;
        y_2 = temp;
    }

    if (abs(y_2-y_1) < abs(x_2-x_1))
    {
        float rc = 1.0f*(y_2-y_1)/(x_2-x_1);
        for(xp=x_1; xp<=x_2; xp++)
        {
            for (int i = 0; i < weight; i++)
            {
                yp = round(yFloat);
                UB_VGA_SetPixel(xp, yp - offset + i, color);
            }
                yFloat = (yFloat + rc);
            
        }
    }
    else
    {
        
        float rc = 1.0f*(x_2-x_1)/(y_2-y_1);
        for(yp=y_1; yp<=y_2; yp++)
        {
            for (int i = 0; i < weight; i++)
            {
                xp = round(xFloat);
                UB_VGA_SetPixel(xp - offset + i, yp, color);
               
            }
             xFloat = (xFloat + rc);
        }
    }
}

int API_draw_rectangle(int x, int y, int width, int height, int color, int filled, int reserved, int reserved1)
{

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