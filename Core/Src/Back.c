#include "main.h"
#include "Fonts.h"
#include "stm32_ub_vga_screen.h"
#include "math.h"
#include <stdlib.h>
#include <sys/_intsup.h>

// Functie voor het invoegen van teskt
int API_draw_text(int x_lup, int y_lup, int color, char *text, char *fontname, int fontsize, int fontstyle, int reserved)
{
    for(int i = 0; text[i] != '\0'; i++)
    {
        int x = x_lup + i * 8;
        for(int rij = 0; rij < 16; rij++)
        {
            int bits = font_custom[(int)text[i]][rij];
            for(int col = 0; col < 16; col++)
            {
                int mask = 1 << col;
                if (bits & mask)
                {
                    UB_VGA_SetPixel(x + col, y_lup + rij, color);
                }
            }
        }
    }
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

}

int API_draw_figure(int x_1, int y_1, int x_2, int y_2, int x_3, int y_3, int x_4, int y_4, int x_5, int y_5, int color, int reserved)
{
    
}