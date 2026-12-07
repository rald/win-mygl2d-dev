/*
 * Easy GL2D
 *
 * Original author: Relminator (Richard Eric M. Lope, BSN, RN), 2010
 * http://rel.betterwebber.com
 */

#ifndef GL2D_H_INCLUDED
#define GL2D_H_INCLUDED

#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <GL/glfw.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define ARGB_A(u) (((u) >> 24) & 0x000000FFu)
#define ARGB_R(u) (((u) >> 16) & 0x000000FFu)
#define ARGB_G(u) (((u) >> 8)  & 0x000000FFu)
#define ARGB_B(u) (((u) >> 0)  & 0x000000FFu)

#define RGBA(r, g, b, a) \
    (((GLuint)(a) << 24) | ((GLuint)(r) << 16) | ((GLuint)(g) << 8) | (GLuint)(b))

#define GL2D_RGBA(r, g, b, a) RGBA((b), (g), (r), (a))

/******************************************************************************
 * ENUMS AND STRUCTURES
 ******************************************************************************/

/*
 * Bitmask flags for flipping sprites.
 * Combine GL2D_FLIP_V and GL2D_FLIP_H with '|' to flip on both axes.
 */
typedef enum GL2D_FLIP_MODE
{
    GL2D_FLIP_NONE = 1 << 0,
    GL2D_FLIP_V    = 1 << 1,
    GL2D_FLIP_H    = 1 << 2
} GL2D_FLIP_MODE;

typedef enum GL2D_BLEND_MODE
{
    GL2D_TRANS = 0,
    GL2D_SOLID,
    GL2D_BLENDED,
    GL2D_GLOW,
    GL2D_ALPHA,
    GL2D_BLACK
} GL2D_BLEND_MODE;

/*
 * Holds sprite dimensions, UV coordinates, and VRAM texture handle.
 */
typedef struct glImage
{
    int    width;
    int    height;
    float  u_off;
    float  v_off;
    float  u_width;
    float  v_height;
    GLuint textureID;
} glImage;

/******************************************************************************
 * SCREEN, STATE & BLENDING
 ******************************************************************************/

void glScreenInit(char *title, int width, int height);
void glBlendMode(GL2D_BLEND_MODE mode);
void glClearScreen(void);

/******************************************************************************
 * PRIMITIVES
 ******************************************************************************/

void glLineGlow(int x1, int y1, int x2, int y2, int width, GLuint color);
void glPutPixel(int x1, int y1, GLuint color);
void glLine(int x1, int y1, int x2, int y2, GLuint color);
void glLineGradient(int x1, int y1, int x2, int y2, GLuint color1, GLuint color2);

void glBox(int x1, int y1, int x2, int y2, GLuint color);
void glBoxFilled(int x1, int y1, int x2, int y2, GLuint color);
void glBoxFilledGradient(int x1, int y1, int x2, int y2,
                         GLuint color1, GLuint color2,
                         GLuint color3, GLuint color4);

void glTriangle(int x1, int y1, int x2, int y2, int x3, int y3, GLuint color);
void glTriangleFilled(int x1, int y1, int x2, int y2, int x3, int y3, GLuint color);
void glTriangleFilledGradient(int x1, int y1, int x2, int y2, int x3, int y3,
                              GLuint color1, GLuint color2, GLuint color3);

void glEllipse(int x, int y, int a, int b, int degrees, GLuint color);
void glEllipseFilled(int x, int y, int a, int b, int degrees, GLuint color);

/******************************************************************************
 * SPRITES
 ******************************************************************************/

/*
 * Draws a sprite at (x, y).
 */
void glSprite(int x, int y, int flipmode, const glImage *spr);

/*
 * Draws a uniformly scaled sprite with top-left at (x, y).
 */
void glSpriteScale(int x, int y, float scale, int flipmode, const glImage *spr);

/*
 * Draws a sprite centered at (x, y) and rotated by `angle` (in degrees).
 */
void glSpriteRotate(int x, int y, int angle, int flipmode, const glImage *spr);

/*
 * Draws a sprite centered at (x, y), scaled by `scale`, and rotated by `angle` (in degrees).
 */
void glSpriteRotateScale(int x, int y, int angle, float scale, int flipmode, const glImage *spr);

/*
 * Initializes a spriteset using Texture Packer UV coordinates (x, y, w, h per frame).
 * filtermode should be GL_NEAREST or GL_LINEAR.
 * Returns the OpenGL texture ID, or 0 on failure.
 */
GLuint glLoadSpriteset(const char *filename,
                       glImage *sprite,
                       int width,
                       int height,
                       int numframes,
                       const unsigned int *texcoords,
                       GLuint filtermode);

/*
 * Loads a single-image sprite texture and initializes `sprite`.
 * filtermode should be GL_NEAREST or GL_LINEAR.
 * Returns the OpenGL texture ID, or 0 on failure.
 */
GLuint glLoadSprite(const char *filename,
                    glImage *sprite,
                    int width,
                    int height,
                    GLuint filtermode);


void FontInit();

void glPrint( int x, int y, const char *text, const GLuint color );


#endif /* GL2D_H_INCLUDED */
