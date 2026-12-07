#include <stdio.h>
#include <math.h>
#include <stdbool.h>
#include <GL/glfw.h>

#include "gl2d.h"

#define SCREEN_WIDTH  640
#define SCREEN_HEIGHT 480
#define NUM_PAGES     4

/* Create a procedural 32x32 checkerboard + border texture for sprite demos */
static void create_demo_sprite(glImage *spr)
{
    unsigned int pixels[32 * 32];
    for (int y = 0; y < 32; y++)
    {
        for (int x = 0; x < 32; x++)
        {
            bool border = (x < 2 || x >= 30 || y < 2 || y >= 30);
            bool arrow  = (y >= 8 && y <= 23 && x >= 12 && x <= 19) ||
                          (y >= 6 && y <= 12 && x >= (16 - (12 - y)) && x <= (16 + (12 - y)));
            if (border)
                pixels[y * 32 + x] = 0xFFFFFFFF; /* White border */
            else if (arrow)
                pixels[y * 32 + x] = 0xFF00FFFF; /* Yellow-ish arrow (BGRA/RGBA) */
            else if (((x / 4) + (y / 4)) % 2 == 0)
                pixels[y * 32 + x] = 0xFFCC4422; /* Blue tile */
            else
                pixels[y * 32 + x] = 0xFF4488EE; /* Orange tile */
        }
    }

    GLuint texID = 0;
    glGenTextures(1, &texID);
    glBindTexture(GL_TEXTURE_2D, texID);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 32, 32, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);

    spr->width     = 32;
    spr->height    = 32;
    spr->u_off     = 0.0f;
    spr->v_off     = 0.0f;
    spr->u_width   = 1.0f;
    spr->v_height  = 1.0f;
    spr->textureID = texID;
}

static void draw_page_primitives(int frame)
{
    float t = frame * 0.03f;

    /* Pixels */
    glPrint(20, 45, "glPutPixel:", GL2D_RGBA(200, 200, 200, 255));
    for (int i = 0; i < 40; i++)
    {
        int px = 30 + (i * 7) % 120;
        int py = 70 + (int)(sinf(t + i * 0.4f) * 15.0f) + 15;
        glPutPixel(px, py, GL2D_RGBA(100 + (i * 3) % 155, 255, 180, 255));
    }

    /* Lines */
    glPrint(20, 120, "glLine & glLineGradient:", GL2D_RGBA(200, 200, 200, 255));
    glLine(20, 145, 160, 145, GL2D_RGBA(255, 80, 80, 255));
    glLineGradient(20, 165, 160, 195,
                   GL2D_RGBA(255, 0, 128, 255),
                   GL2D_RGBA(0, 255, 255, 255));

    /* Boxes */
    glPrint(20, 220, "glBox / Filled / Gradient:", GL2D_RGBA(200, 200, 200, 255));
    glBox(20, 245, 80, 305, GL2D_RGBA(255, 255, 0, 255));
    glBoxFilled(95, 245, 155, 305, GL2D_RGBA(0, 180, 255, 255));
    glBoxFilledGradient(170, 245, 250, 305,
                        GL2D_RGBA(255, 0, 0, 255),
                        GL2D_RGBA(0, 255, 0, 255),
                        GL2D_RGBA(0, 0, 255, 255),
                        GL2D_RGBA(255, 255, 0, 255));

    /* Triangles */
    glPrint(330, 45, "glTriangle / Filled / Gradient:", GL2D_RGBA(200, 200, 200, 255));
    glTriangle(360, 75, 330, 135, 390, 135, GL2D_RGBA(0, 255, 128, 255));
    glTriangleFilled(440, 75, 410, 135, 470, 135, GL2D_RGBA(255, 128, 0, 255));
    glTriangleFilledGradient(530, 75, 495, 135, 565, 135,
                             GL2D_RGBA(255, 0, 0, 255),
                             GL2D_RGBA(0, 255, 0, 255),
                             GL2D_RGBA(0, 128, 255, 255));

    /* Ellipses */
    glPrint(330, 170, "glEllipse & glEllipseFilled:", GL2D_RGBA(200, 200, 200, 255));
    glEllipse(400, 255, 55, 25, frame % 360, GL2D_RGBA(255, 100, 255, 255));
    glEllipseFilled(535, 255, 45, 22, (-frame * 2) % 360, GL2D_RGBA(80, 220, 255, 255));
}

static void draw_page_glow_and_blend(int frame)
{
    float t = frame * 0.04f;

    glPrint(20, 45, "glLineGlow (GL2D_GLOW):", GL2D_RGBA(200, 200, 200, 255));
    glBlendMode(GL2D_GLOW);
    int cx = 160, cy = 175;
    for (int i = 0; i < 6; i++)
    {
        float a = t + i * (float)M_PI / 3.0f;
        int x2 = cx + (int)(cosf(a) * 90.0f);
        int y2 = cy + (int)(sinf(a) * 90.0f);
        glLineGlow(cx, cy, x2, y2, 18, GL2D_RGBA(0, 255, 128, 255));
    }

    glBlendMode(GL2D_ALPHA);
    glPrint(340, 45, "Blend Modes:", GL2D_RGBA(200, 200, 200, 255));

    /* Background reference bar */
    glBoxFilled(340, 80, 600, 340, GL2D_RGBA(40, 40, 80, 255));

    /* GL2D_ALPHA */
    glBlendMode(GL2D_ALPHA);
    glBoxFilled(360, 95, 440, 155, GL2D_RGBA(255, 60, 60, 140));
    glPrint(360, 162, "ALPHA", GL2D_RGBA(255, 255, 255, 255));

    /* GL2D_BLENDED (additive alpha) */
    glBlendMode(GL2D_BLENDED);
    glBoxFilled(480, 95, 560, 155, GL2D_RGBA(60, 200, 255, 180));
    glBlendMode(GL2D_ALPHA);
    glPrint(480, 162, "BLENDED", GL2D_RGBA(255, 255, 255, 255));

    /* GL2D_SOLID */
    glBlendMode(GL2D_SOLID);
    glBoxFilled(360, 205, 440, 265, GL2D_RGBA(80, 255, 80, 100));
    glBlendMode(GL2D_ALPHA);
    glPrint(360, 272, "SOLID", GL2D_RGBA(255, 255, 255, 255));

    /* GL2D_BLACK */
    glBlendMode(GL2D_BLACK);
    glBoxFilled(480, 205, 560, 265, GL2D_RGBA(255, 255, 255, 180));
    glBlendMode(GL2D_ALPHA);
    glPrint(480, 272, "BLACK", GL2D_RGBA(255, 255, 255, 255));
}

static void draw_page_sprites(int frame, const glImage *spr)
{
    glPrint(20, 45, "glSprite + Flip Modes:", GL2D_RGBA(200, 200, 200, 255));

    glSprite(40,  80, GL2D_FLIP_NONE, spr);
    glPrint(30, 122, "NONE", GL2D_RGBA(255, 255, 255, 255));

    glSprite(140, 80, GL2D_FLIP_H, spr);
    glPrint(130, 122, "FLIP_H", GL2D_RGBA(255, 255, 255, 255));

    glSprite(240, 80, GL2D_FLIP_V, spr);
    glPrint(230, 122, "FLIP_V", GL2D_RGBA(255, 255, 255, 255));

    glSprite(340, 80, GL2D_FLIP_H | GL2D_FLIP_V, spr);
    glPrint(325, 122, "FLIP_H|V", GL2D_RGBA(255, 255, 255, 255));

    glPrint(20, 185, "glSpriteScale:", GL2D_RGBA(200, 200, 200, 255));
    float pulse = 1.0f + 0.5f * sinf(frame * 0.06f);
    glSpriteScale(40, 215, pulse, GL2D_FLIP_NONE, spr);

    glPrint(220, 185, "glSpriteRotate:", GL2D_RGBA(200, 200, 200, 255));
    glSpriteRotate(270, 255, frame * 2, GL2D_FLIP_NONE, spr);

    glPrint(410, 185, "glSpriteRotateScale:", GL2D_RGBA(200, 200, 200, 255));
    glSpriteRotateScale(490, 255, -frame * 3, 1.5f + 0.4f * cosf(frame * 0.05f),
                        GL2D_FLIP_NONE, spr);
}

static void draw_page_combined(int frame, const glImage *spr)
{
    float t = frame * 0.03f;

    /* Starfield */
    for (int i = 0; i < 60; i++)
    {
        int sx = (i * 97 + frame * (1 + (i % 3))) % SCREEN_WIDTH;
        int sy = 40 + (i * 53) % (SCREEN_HEIGHT - 80);
        glPutPixel(sx, sy, GL2D_RGBA(180, 220, 255, 255));
    }

    /* Glowing laser wave */
    glBlendMode(GL2D_GLOW);
    for (int x = 0; x < SCREEN_WIDTH - 32; x += 32)
    {
        int y1 = 240 + (int)(sinf(t + x * 0.02f) * 60.0f);
        int y2 = 240 + (int)(sinf(t + (x + 32) * 0.02f) * 60.0f);
        glLineGlow(x, y1, x + 32, y2, 16, GL2D_RGBA(0, 180, 255, 255));
    }

    /* Orbiting sprites */
    glBlendMode(GL2D_ALPHA);
    for (int i = 0; i < 5; i++)
    {
        float a = t + i * (2.0f * (float)M_PI / 5.0f);
        int sx = 320 + (int)(cosf(a) * 140.0f);
        int sy = 240 + (int)(sinf(a) * 90.0f);
        glSpriteRotateScale(sx, sy, frame * 3 + i * 45, 1.2f, GL2D_FLIP_NONE, spr);
    }
}

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    char title[] = "Easy GL2D Feature Showcase";
    glScreenInit(title, SCREEN_WIDTH, SCREEN_HEIGHT);
    glfwSwapInterval(1);

    glImage demo_sprite;
    create_demo_sprite(&demo_sprite);

    int frame = 0;
    int page = 0;
    int prev_left = GLFW_RELEASE;
    int prev_right = GLFW_RELEASE;
    bool finished = false;

    const char *page_names[NUM_PAGES] = {
        "1/4: Primitives & Gradients",
        "2/4: Glow & Blend Modes",
        "3/4: Sprites & Transforms",
        "4/4: Combined Demo Scene"
    };

    while (!finished)
    {
        frame++;

        int left_key  = glfwGetKey(GLFW_KEY_LEFT);
        int right_key = glfwGetKey(GLFW_KEY_RIGHT);
        if (left_key == GLFW_PRESS && prev_left == GLFW_RELEASE)
            page = (page + NUM_PAGES - 1) % NUM_PAGES;
        if (right_key == GLFW_PRESS && prev_right == GLFW_RELEASE)
            page = (page + 1) % NUM_PAGES;
        prev_left = left_key;
        prev_right = right_key;

        glClearScreen();
        glBlendMode(GL2D_ALPHA);

        switch (page)
        {
            case 0: draw_page_primitives(frame); break;
            case 1: draw_page_glow_and_blend(frame); break;
            case 2: draw_page_sprites(frame, &demo_sprite); break;
            case 3: draw_page_combined(frame, &demo_sprite); break;
        }

        /* HUD */
        glBlendMode(GL2D_ALPHA);
        glBoxFilled(0, 0, SCREEN_WIDTH - 1, 28, GL2D_RGBA(20, 20, 35, 220));
        glPrint(10, 8, page_names[page], GL2D_RGBA(255, 255, 0, 255));
        glPrint(342, 8, "[LEFT/RIGHT] Page [ESC] Quit", GL2D_RGBA(200, 200, 200, 255));

        double time_start = glfwGetTime();
        while ((glfwGetTime() - time_start) < (1.0 / 60.0)) {}

        glfwSwapBuffers();
        finished = glfwGetKey(GLFW_KEY_ESC) || !glfwGetWindowParam(GLFW_OPENED);
    }

    glfwTerminate();
    return 0;
}
