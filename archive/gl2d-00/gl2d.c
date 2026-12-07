/*
 * Easy GL2D
 *
 * Original author: Relminator (Richard Eric M. Lope, BSN, RN), 2010
 * http://rel.betterwebber.com
 */

#include "gl2d.h"

#ifndef GL_BGRA
#define GL_BGRA 0x80E1
#endif

static GLuint gCurrentTexture = 0;

/******************************************************************************
 * PRIVATE HELPERS
 ******************************************************************************/

static void gl2d_set_color(GLuint color)
{
    glColor4ub((GLubyte)ARGB_R(color),
               (GLubyte)ARGB_G(color),
               (GLubyte)ARGB_B(color),
               (GLubyte)ARGB_A(color));
}

static void gl2d_reset_color(void)
{
    glColor4ub(255, 255, 255, 255);
}

static void gl2d_bind_texture(GLuint textureID)
{
    if (textureID != gCurrentTexture)
    {
        glBindTexture(GL_TEXTURE_2D, textureID);
        gCurrentTexture = textureID;
    }
}

static void gl2d_configure_2d_state(int width, int height)
{
    gCurrentTexture = 0;

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glDisable(GL_STENCIL_TEST);
    glDisable(GL_TEXTURE_1D);
    glDisable(GL_LIGHTING);
    glDisable(GL_LOGIC_OP);
    glDisable(GL_DITHER);
    glDisable(GL_FOG);

    glEnable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glEnable(GL_ALPHA_TEST);
    glAlphaFunc(GL_GREATER, 0.0f);

    glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);

    glPointSize(1.0f);
    glLineWidth(1.0f);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0.0, (double)width, (double)height, 0.0, -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glTranslatef(0.375f, 0.375f, 0.0f);
}

static void gl2d_apply_texture_params(GLuint filtermode)
{
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, (GLint)filtermode);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, (GLint)filtermode);
    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
}

static bool gl2d_load_texture_file(const char *filename)
{
    if (!filename || !glfwLoadTexture2D(filename, GLFW_BUILD_MIPMAPS_BIT | GLFW_ORIGIN_UL_BIT))
    {
        fprintf(stderr, "Easy GL2D: Error loading texture '%s'\n", filename ? filename : "(null)");
        return false;
    }
    return true;
}

static GLuint gl2d_get_glow_texture(void)
{
    static GLuint textureID = 0;

    if (textureID == 0)
    {
        const int IMAGE_WIDTH = 32;
        const int IMAGE_HEIGHT = 32;

        /* First 8 entries are legacy header padding preserved from original data. */
        static const unsigned int image_array[] = {
            0x00000007, 0x00000004, 0x00000020, 0x00000020, 0x00000080, 0x00000000,
            0x00000000, 0x00000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000,
            0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000,
            0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000,
            0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000,
            0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000,
            0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000,
            0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000,
            0xFF000000, 0xFF000000, 0xFF000000, 0xFF010101, 0xFF010101, 0xFF020202,
            0xFF020202, 0xFF030303, 0xFF030303, 0xFF030303, 0xFF020202, 0xFF020202,
            0xFF010101, 0xFF010101, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000,
            0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000,
            0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000,
            0xFF000000, 0xFF000000, 0xFF000000, 0xFF010101, 0xFF020202, 0xFF030303,
            0xFF040404, 0xFF050505, 0xFF060606, 0xFF060606, 0xFF060606, 0xFF060606,
            0xFF060606, 0xFF050505, 0xFF040404, 0xFF030303, 0xFF020202, 0xFF010101,
            0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000,
            0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000,
            0xFF000000, 0xFF000000, 0xFF000000, 0xFF010101, 0xFF020202, 0xFF040404,
            0xFF050505, 0xFF070707, 0xFF080808, 0xFF090909, 0xFF0A0A0A, 0xFF0B0B0B,
            0xFF0B0B0B, 0xFF0B0B0B, 0xFF0A0A0A, 0xFF090909, 0xFF080808, 0xFF070707,
            0xFF050505, 0xFF040404, 0xFF020202, 0xFF010101, 0xFF000000, 0xFF000000,
            0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000,
            0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF010101, 0xFF030303,
            0xFF050505, 0xFF070707, 0xFF090909, 0xFF0B0B0B, 0xFF0C0C0C, 0xFF0E0E0E,
            0xFF0F0F0F, 0xFF0F0F0F, 0xFF101010, 0xFF0F0F0F, 0xFF0F0F0F, 0xFF0E0E0E,
            0xFF0C0C0C, 0xFF0B0B0B, 0xFF090909, 0xFF070707, 0xFF050505, 0xFF030303,
            0xFF010101, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000,
            0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF010101,
            0xFF030303, 0xFF060606, 0xFF080808, 0xFF0B0B0B, 0xFF0D0D0D, 0xFF0F0F0F,
            0xFF111111, 0xFF131313, 0xFF141414, 0xFF151515, 0xFF151515, 0xFF151515,
            0xFF141414, 0xFF131313, 0xFF111111, 0xFF0F0F0F, 0xFF0D0D0D, 0xFF0B0B0B,
            0xFF080808, 0xFF060606, 0xFF030303, 0xFF010101, 0xFF000000, 0xFF000000,
            0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000,
            0xFF010101, 0xFF030303, 0xFF060606, 0xFF090909, 0xFF0C0C0C, 0xFF0E0E0E,
            0xFF121212, 0xFF141414, 0xFF161616, 0xFF181818, 0xFF191919, 0xFF1A1A1A,
            0xFF1B1B1B, 0xFF1A1A1A, 0xFF191919, 0xFF181818, 0xFF161616, 0xFF141414,
            0xFF121212, 0xFF0E0E0E, 0xFF0C0C0C, 0xFF090909, 0xFF060606, 0xFF030303,
            0xFF010101, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000,
            0xFF000000, 0xFF010101, 0xFF030303, 0xFF060606, 0xFF090909, 0xFF0C0C0C,
            0xFF0F0F0F, 0xFF131313, 0xFF161616, 0xFF191919, 0xFF1B1B1B, 0xFF1E1E1E,
            0xFF1F1F1F, 0xFF202020, 0xFF212121, 0xFF202020, 0xFF1F1F1F, 0xFF1E1E1E,
            0xFF1B1B1B, 0xFF191919, 0xFF161616, 0xFF131313, 0xFF0F0F0F, 0xFF0C0C0C,
            0xFF090909, 0xFF060606, 0xFF030303, 0xFF010101, 0xFF000000, 0xFF000000,
            0xFF000000, 0xFF000000, 0xFF000000, 0xFF020202, 0xFF050505, 0xFF080808,
            0xFF0C0C0C, 0xFF0F0F0F, 0xFF131313, 0xFF171717, 0xFF1B1B1B, 0xFF1E1E1E,
            0xFF212121, 0xFF232323, 0xFF252525, 0xFF262626, 0xFF272727, 0xFF262626,
            0xFF252525, 0xFF232323, 0xFF212121, 0xFF1E1E1E, 0xFF1B1B1B, 0xFF171717,
            0xFF131313, 0xFF0F0F0F, 0xFF0C0C0C, 0xFF080808, 0xFF050505, 0xFF020202,
            0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF010101, 0xFF040404,
            0xFF070707, 0xFF0B0B0B, 0xFF0E0E0E, 0xFF131313, 0xFF171717, 0xFF1B1B1B,
            0xFF1F1F1F, 0xFF232323, 0xFF262626, 0xFF292929, 0xFF2B2B2B, 0xFF2C2C2C,
            0xFF2C2C2C, 0xFF2C2C2C, 0xFF2B2B2B, 0xFF292929, 0xFF262626, 0xFF232323,
            0xFF1F1F1F, 0xFF1B1B1B, 0xFF171717, 0xFF131313, 0xFF0E0E0E, 0xFF0B0B0B,
            0xFF070707, 0xFF040404, 0xFF010101, 0xFF000000, 0xFF000000, 0xFF000000,
            0xFF020202, 0xFF050505, 0xFF090909, 0xFF0D0D0D, 0xFF121212, 0xFF161616,
            0xFF1B1B1B, 0xFF1F1F1F, 0xFF242424, 0xFF282828, 0xFF2B2B2B, 0xFF2E2E2E,
            0xFF313131, 0xFF323232, 0xFF323232, 0xFF323232, 0xFF313131, 0xFF2E2E2E,
            0xFF2B2B2B, 0xFF282828, 0xFF242424, 0xFF1F1F1F, 0xFF1B1B1B, 0xFF161616,
            0xFF121212, 0xFF0D0D0D, 0xFF090909, 0xFF050505, 0xFF020202, 0xFF000000,
            0xFF000000, 0xFF010101, 0xFF030303, 0xFF070707, 0xFF0B0B0B, 0xFF0F0F0F,
            0xFF141414, 0xFF191919, 0xFF1E1E1E, 0xFF232323, 0xFF282828, 0xFF2C2C2C,
            0xFF303030, 0xFF333333, 0xFF363636, 0xFF383838, 0xFF383838, 0xFF383838,
            0xFF363636, 0xFF333333, 0xFF303030, 0xFF2C2C2C, 0xFF282828, 0xFF232323,
            0xFF1E1E1E, 0xFF191919, 0xFF141414, 0xFF0F0F0F, 0xFF0B0B0B, 0xFF070707,
            0xFF030303, 0xFF010101, 0xFF000000, 0xFF010101, 0xFF040404, 0xFF080808,
            0xFF0C0C0C, 0xFF111111, 0xFF161616, 0xFF1B1B1B, 0xFF212121, 0xFF262626,
            0xFF2B2B2B, 0xFF303030, 0xFF343434, 0xFF383838, 0xFF3B3B3B, 0xFF3D3D3D,
            0xFF3D3D3D, 0xFF3D3D3D, 0xFF3B3B3B, 0xFF383838, 0xFF343434, 0xFF303030,
            0xFF2B2B2B, 0xFF262626, 0xFF212121, 0xFF1B1B1B, 0xFF161616, 0xFF111111,
            0xFF0C0C0C, 0xFF080808, 0xFF040404, 0xFF010101, 0xFF000000, 0xFF020202,
            0xFF050505, 0xFF090909, 0xFF0E0E0E, 0xFF131313, 0xFF181818, 0xFF1E1E1E,
            0xFF232323, 0xFF292929, 0xFF2E2E2E, 0xFF333333, 0xFF383838, 0xFF3C3C3C,
            0xFF3F3F3F, 0xFF424242, 0xFF424242, 0xFF424242, 0xFF3F3F3F, 0xFF3C3C3C,
            0xFF383838, 0xFF333333, 0xFF2E2E2E, 0xFF292929, 0xFF232323, 0xFF1E1E1E,
            0xFF181818, 0xFF131313, 0xFF0E0E0E, 0xFF090909, 0xFF050505, 0xFF020202,
            0xFF000000, 0xFF020202, 0xFF060606, 0xFF0A0A0A, 0xFF0F0F0F, 0xFF141414,
            0xFF191919, 0xFF1F1F1F, 0xFF252525, 0xFF2B2B2B, 0xFF313131, 0xFF363636,
            0xFF3B3B3B, 0xFF3F3F3F, 0xFF434343, 0xFF454545, 0xFF474747, 0xFF454545,
            0xFF434343, 0xFF3F3F3F, 0xFF3B3B3B, 0xFF363636, 0xFF313131, 0xFF2B2B2B,
            0xFF252525, 0xFF1F1F1F, 0xFF191919, 0xFF141414, 0xFF0F0F0F, 0xFF0A0A0A,
            0xFF060606, 0xFF020202, 0xFF000000, 0xFF030303, 0xFF060606, 0xFF0B0B0B,
            0xFF0F0F0F, 0xFF151515, 0xFF1A1A1A, 0xFF202020, 0xFF262626, 0xFF2C2C2C,
            0xFF323232, 0xFF383838, 0xFF3D3D3D, 0xFF424242, 0xFF454545, 0xFFAEAEAE,
            0xFFD3D3D3, 0xFF454545, 0xFF454545, 0xFF424242, 0xFF3D3D3D, 0xFF383838,
            0xFF323232, 0xFF2C2C2C, 0xFF262626, 0xFF202020, 0xFF1A1A1A, 0xFF151515,
            0xFF0F0F0F, 0xFF0B0B0B, 0xFF060606, 0xFF030303, 0xFF000000, 0xFF030303,
            0xFF060606, 0xFF0B0B0B, 0xFF101010, 0xFF151515, 0xFF1B1B1B, 0xFF212121,
            0xFF272727, 0xFF2C2C2C, 0xFF323232, 0xFF383838, 0xFF3D3D3D, 0xFF424242,
            0xFF474747, 0xFFD3D3D3, 0xFFFFFFFF, 0xFF454545, 0xFF474747, 0xFF424242,
            0xFF3D3D3D, 0xFF383838, 0xFF323232, 0xFF2C2C2C, 0xFF272727, 0xFF212121,
            0xFF1B1B1B, 0xFF151515, 0xFF101010, 0xFF0B0B0B, 0xFF060606, 0xFF030303,
            0xFF000000, 0xFF030303, 0xFF060606, 0xFF0B0B0B, 0xFF0F0F0F, 0xFF151515,
            0xFF1A1A1A, 0xFF202020, 0xFF262626, 0xFF2C2C2C, 0xFF323232, 0xFF383838,
            0xFF3D3D3D, 0xFF424242, 0xFF454545, 0xFF454545, 0xFF454545, 0xFF454545,
            0xFF454545, 0xFF424242, 0xFF3D3D3D, 0xFF383838, 0xFF323232, 0xFF2C2C2C,
            0xFF262626, 0xFF202020, 0xFF1A1A1A, 0xFF151515, 0xFF0F0F0F, 0xFF0B0B0B,
            0xFF060606, 0xFF030303, 0xFF000000, 0xFF020202, 0xFF060606, 0xFF0A0A0A,
            0xFF0F0F0F, 0xFF141414, 0xFF191919, 0xFF1F1F1F, 0xFF252525, 0xFF2B2B2B,
            0xFF313131, 0xFF363636, 0xFF3B3B3B, 0xFF3F3F3F, 0xFF434343, 0xFF454545,
            0xFF474747, 0xFF454545, 0xFF434343, 0xFF3F3F3F, 0xFF3B3B3B, 0xFF363636,
            0xFF313131, 0xFF2B2B2B, 0xFF252525, 0xFF1F1F1F, 0xFF191919, 0xFF141414,
            0xFF0F0F0F, 0xFF0A0A0A, 0xFF060606, 0xFF020202, 0xFF000000, 0xFF020202,
            0xFF050505, 0xFF090909, 0xFF0E0E0E, 0xFF131313, 0xFF181818, 0xFF1E1E1E,
            0xFF232323, 0xFF292929, 0xFF2E2E2E, 0xFF333333, 0xFF383838, 0xFF3C3C3C,
            0xFF3F3F3F, 0xFF424242, 0xFF424242, 0xFF424242, 0xFF3F3F3F, 0xFF3C3C3C,
            0xFF383838, 0xFF333333, 0xFF2E2E2E, 0xFF292929, 0xFF232323, 0xFF1E1E1E,
            0xFF181818, 0xFF131313, 0xFF0E0E0E, 0xFF090909, 0xFF050505, 0xFF020202,
            0xFF000000, 0xFF010101, 0xFF040404, 0xFF080808, 0xFF0C0C0C, 0xFF111111,
            0xFF161616, 0xFF1B1B1B, 0xFF212121, 0xFF262626, 0xFF2B2B2B, 0xFF303030,
            0xFF343434, 0xFF383838, 0xFF3B3B3B, 0xFF3D3D3D, 0xFF3D3D3D, 0xFF3D3D3D,
            0xFF3B3B3B, 0xFF383838, 0xFF343434, 0xFF303030, 0xFF2B2B2B, 0xFF262626,
            0xFF212121, 0xFF1B1B1B, 0xFF161616, 0xFF111111, 0xFF0C0C0C, 0xFF080808,
            0xFF040404, 0xFF010101, 0xFF000000, 0xFF010101, 0xFF030303, 0xFF070707,
            0xFF0B0B0B, 0xFF0F0F0F, 0xFF141414, 0xFF191919, 0xFF1E1E1E, 0xFF232323,
            0xFF282828, 0xFF2C2C2C, 0xFF303030, 0xFF333333, 0xFF363636, 0xFF383838,
            0xFF383838, 0xFF383838, 0xFF363636, 0xFF333333, 0xFF303030, 0xFF2C2C2C,
            0xFF282828, 0xFF232323, 0xFF1E1E1E, 0xFF191919, 0xFF141414, 0xFF0F0F0F,
            0xFF0B0B0B, 0xFF070707, 0xFF030303, 0xFF010101, 0xFF000000, 0xFF000000,
            0xFF020202, 0xFF050505, 0xFF090909, 0xFF0D0D0D, 0xFF121212, 0xFF161616,
            0xFF1B1B1B, 0xFF1F1F1F, 0xFF242424, 0xFF282828, 0xFF2B2B2B, 0xFF2E2E2E,
            0xFF313131, 0xFF323232, 0xFF323232, 0xFF323232, 0xFF313131, 0xFF2E2E2E,
            0xFF2B2B2B, 0xFF282828, 0xFF242424, 0xFF1F1F1F, 0xFF1B1B1B, 0xFF161616,
            0xFF121212, 0xFF0D0D0D, 0xFF090909, 0xFF050505, 0xFF020202, 0xFF000000,
            0xFF000000, 0xFF000000, 0xFF010101, 0xFF040404, 0xFF070707, 0xFF0B0B0B,
            0xFF0E0E0E, 0xFF131313, 0xFF171717, 0xFF1B1B1B, 0xFF1F1F1F, 0xFF232323,
            0xFF262626, 0xFF292929, 0xFF2B2B2B, 0xFF2C2C2C, 0xFF2C2C2C, 0xFF2C2C2C,
            0xFF2B2B2B, 0xFF292929, 0xFF262626, 0xFF232323, 0xFF1F1F1F, 0xFF1B1B1B,
            0xFF171717, 0xFF131313, 0xFF0E0E0E, 0xFF0B0B0B, 0xFF070707, 0xFF040404,
            0xFF010101, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF020202,
            0xFF050505, 0xFF080808, 0xFF0C0C0C, 0xFF0F0F0F, 0xFF131313, 0xFF171717,
            0xFF1B1B1B, 0xFF1E1E1E, 0xFF212121, 0xFF232323, 0xFF252525, 0xFF262626,
            0xFF272727, 0xFF262626, 0xFF252525, 0xFF232323, 0xFF212121, 0xFF1E1E1E,
            0xFF1B1B1B, 0xFF171717, 0xFF131313, 0xFF0F0F0F, 0xFF0C0C0C, 0xFF080808,
            0xFF050505, 0xFF020202, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000,
            0xFF000000, 0xFF010101, 0xFF030303, 0xFF060606, 0xFF090909, 0xFF0C0C0C,
            0xFF0F0F0F, 0xFF131313, 0xFF161616, 0xFF191919, 0xFF1B1B1B, 0xFF1E1E1E,
            0xFF1F1F1F, 0xFF202020, 0xFF212121, 0xFF202020, 0xFF1F1F1F, 0xFF1E1E1E,
            0xFF1B1B1B, 0xFF191919, 0xFF161616, 0xFF131313, 0xFF0F0F0F, 0xFF0C0C0C,
            0xFF090909, 0xFF060606, 0xFF030303, 0xFF010101, 0xFF000000, 0xFF000000,
            0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF010101, 0xFF030303,
            0xFF060606, 0xFF090909, 0xFF0C0C0C, 0xFF0E0E0E, 0xFF121212, 0xFF141414,
            0xFF161616, 0xFF181818, 0xFF191919, 0xFF1A1A1A, 0xFF1B1B1B, 0xFF1A1A1A,
            0xFF191919, 0xFF181818, 0xFF161616, 0xFF141414, 0xFF121212, 0xFF0E0E0E,
            0xFF0C0C0C, 0xFF090909, 0xFF060606, 0xFF030303, 0xFF010101, 0xFF000000,
            0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000,
            0xFF000000, 0xFF010101, 0xFF030303, 0xFF060606, 0xFF080808, 0xFF0B0B0B,
            0xFF0D0D0D, 0xFF0F0F0F, 0xFF111111, 0xFF131313, 0xFF141414, 0xFF151515,
            0xFF151515, 0xFF151515, 0xFF141414, 0xFF131313, 0xFF111111, 0xFF0F0F0F,
            0xFF0D0D0D, 0xFF0B0B0B, 0xFF080808, 0xFF060606, 0xFF030303, 0xFF010101,
            0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000,
            0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF010101, 0xFF030303,
            0xFF050505, 0xFF070707, 0xFF090909, 0xFF0B0B0B, 0xFF0C0C0C, 0xFF0E0E0E,
            0xFF0F0F0F, 0xFF0F0F0F, 0xFF101010, 0xFF0F0F0F, 0xFF0F0F0F, 0xFF0E0E0E,
            0xFF0C0C0C, 0xFF0B0B0B, 0xFF090909, 0xFF070707, 0xFF050505, 0xFF030303,
            0xFF010101, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000,
            0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000,
            0xFF000000, 0xFF010101, 0xFF020202, 0xFF040404, 0xFF050505, 0xFF070707,
            0xFF080808, 0xFF090909, 0xFF0A0A0A, 0xFF0B0B0B, 0xFF0B0B0B, 0xFF0B0B0B,
            0xFF0A0A0A, 0xFF090909, 0xFF080808, 0xFF070707, 0xFF050505, 0xFF040404,
            0xFF020202, 0xFF010101, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000,
            0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000,
            0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF010101,
            0xFF020202, 0xFF030303, 0xFF040404, 0xFF050505, 0xFF060606, 0xFF060606,
            0xFF060606, 0xFF060606, 0xFF060606, 0xFF050505, 0xFF040404, 0xFF030303,
            0xFF020202, 0xFF010101, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000,
            0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000,
            0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000,
            0xFF000000, 0xFF000000, 0xFF000000, 0xFF010101, 0xFF010101, 0xFF020202,
            0xFF020202, 0xFF030303, 0xFF030303, 0xFF030303, 0xFF020202, 0xFF020202,
            0xFF010101, 0xFF010101, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000,
            0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000
        };

        glGenTextures(1, &textureID);
        glBindTexture(GL_TEXTURE_2D, textureID);

        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, IMAGE_WIDTH, IMAGE_HEIGHT,
                     0, GL_BGRA, GL_UNSIGNED_BYTE, image_array + 8);

        gl2d_apply_texture_params(GL_LINEAR);
    }

    return textureID;
}

static void gl2d_compute_uvs(const glImage *spr, int flipmode,
                             float *u1, float *u2, float *v1, float *v2)
{
    const float u_start = spr->u_off;
    const float u_end   = spr->u_off + spr->u_width;
    const float v_start = spr->v_off;
    const float v_end   = spr->v_off + spr->v_height;

    if (flipmode & GL2D_FLIP_H)
    {
        *u1 = u_end;
        *u2 = u_start;
    }
    else
    {
        *u1 = u_start;
        *u2 = u_end;
    }

    if (flipmode & GL2D_FLIP_V)
    {
        *v1 = v_end;
        *v2 = v_start;
    }
    else
    {
        *v1 = v_start;
        *v2 = v_end;
    }
}

static void gl2d_emit_sprite_quad(int x1, int y1, int x2, int y2,
                                  float u1, float u2, float v1, float v2)
{
    glBegin(GL_QUADS);
        glTexCoord2f(u1, v1); glVertex2i(x1, y1);
        glTexCoord2f(u1, v2); glVertex2i(x1, y2);
        glTexCoord2f(u2, v2); glVertex2i(x2, y2);
        glTexCoord2f(u2, v1); glVertex2i(x2, y1);
    glEnd();
}

static void gl2d_draw_ellipse_shape(GLenum primitive_mode,
                                    int x, int y, int a, int b,
                                    int degrees, GLuint color)
{
    const float pi = (float)M_PI;
    const float twopi = 2.0f * pi;
    const int face_length = 8;
    const int max_faces = 256;
    const int min_faces = 16;

    const float af = (float)a;
    const float bf = (float)b;
    const float sum = af + bf;
    const float diff = af - bf;
    const float denom = sum * sum;
    const float h = (denom > 0.0f) ? ((diff * diff) / denom) : 0.0f;

    const float q = h * 0.25f;
    const float one_minus_q = 1.0f - q;
    const float term = (one_minus_q != 0.0f) ? (1.0f / one_minus_q) : 0.0f;
    const float circumference = 0.25f * pi * sum * (3.0f * (1.0f + q) + term);

    int num_faces = (int)(circumference / (float)face_length);
    if (num_faces > max_faces) num_faces = max_faces;
    if (num_faces < min_faces) num_faces = min_faces;
    num_faces -= (num_faces & 3);
    if (num_faces < 4) num_faces = 4;

    const float angle = (float)degrees * pi / 180.0f;
    const float step = twopi / (float)num_faces;
    const float s = sinf(step);
    const float c = cosf(step);
    const float ax = cosf(angle);
    const float ay = sinf(angle);

    float xx = 1.0f;
    float yy = 0.0f;

    glDisable(GL_TEXTURE_2D);
    gl2d_set_color(color);

    glBegin(primitive_mode);
        for (int i = 0; i < num_faces; i++)
        {
            const float xt = xx;
            xx = c * xx - s * yy;
            yy = s * xt + c * yy;
            glVertex2f((float)x + af * xx * ax - bf * yy * ay,
                       (float)y + af * xx * ay + bf * yy * ax);
        }
        glVertex2f((float)x + af * ax, (float)y + af * ay);
    glEnd();

    glEnable(GL_TEXTURE_2D);
    gl2d_reset_color();
}

/******************************************************************************
 * SCREEN, STATE & BLENDING
 ******************************************************************************/

void glScreenInit(char *title, int width, int height)
{
    if (width <= 0) width = 640;
    if (height <= 0) height = 480;

    if (!glfwInit())
    {
        fprintf(stderr, "Easy GL2D: Failed to initialize GLFW\n");
        return;
    }

    if (!glfwOpenWindow(width, height, 0, 0, 0, 0, 0, 0, GLFW_WINDOW))
    {
        fprintf(stderr, "Easy GL2D: Failed to open GLFW window\n");
        glfwTerminate();
        return;
    }

    glfwSetWindowTitle(title);

    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    const double fovy = 45.0;
    const double aspect = (double)width / (double)height;
    const double znear = 1.0;
    const double zfar = 500.0;
    gluPerspective(fovy, aspect, znear, zfar);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glShadeModel(GL_SMOOTH);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClearDepth(1.0);
    glDepthFunc(GL_LEQUAL);
    glEnable(GL_COLOR_MATERIAL);
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
    glPolygonMode(GL_FRONT, GL_FILL);

    gl2d_configure_2d_state(width, height);
}

void glBlendMode(GL2D_BLEND_MODE mode)
{
    switch (mode)
    {
        case GL2D_SOLID:
            glDisable(GL_BLEND);
            glDisable(GL_ALPHA_TEST);
            break;

        case GL2D_BLENDED:
            glEnable(GL_BLEND);
            glEnable(GL_ALPHA_TEST);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE);
            break;

        case GL2D_GLOW:
            glEnable(GL_BLEND);
            glEnable(GL_ALPHA_TEST);
            glBlendFunc(GL_ONE, GL_ONE);
            break;

        case GL2D_ALPHA:
            glEnable(GL_BLEND);
            glEnable(GL_ALPHA_TEST);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            break;

        case GL2D_BLACK:
            glEnable(GL_BLEND);
            glEnable(GL_ALPHA_TEST);
            glBlendFunc(GL_ZERO, GL_ONE_MINUS_SRC_ALPHA);
            break;

        case GL2D_TRANS:
        default:
            glDisable(GL_BLEND);
            glEnable(GL_ALPHA_TEST);
            break;
    }
}

void glClearScreen(void)
{
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

/******************************************************************************
 * PRIMITIVES
 ******************************************************************************/

void glLineGlow(int x1, int y1, int x2, int y2, int width, GLuint color)
{
    const float dx = (float)(x2 - x1);
    const float dy = (float)(y2 - y1);
    const float leng = sqrtf(dx * dx + dy * dy);

    if (leng <= 0.0001f || width <= 0)
    {
        return;
    }

    const GLuint textureID = gl2d_get_glow_texture();
    gl2d_set_color(color);
    gl2d_bind_texture(textureID);

    const float half_w = (float)width * 0.5f;
    const float nx = (-dy / leng) * half_w;
    const float ny = (dx / leng) * half_w;

    const float lx1 = (float)x2 + nx;
    const float ly1 = (float)y2 + ny;
    const float lx2 = (float)x2 - nx;
    const float ly2 = (float)y2 - ny;
    const float lx3 = (float)x1 - nx;
    const float ly3 = (float)y1 - ny;
    const float lx4 = (float)x1 + nx;
    const float ly4 = (float)y1 + ny;

    /* Main segment */
    glBegin(GL_QUADS);
        glTexCoord2f(0.5f, 0.0f); glVertex3f(lx1, ly1, 0.0f);
        glTexCoord2f(0.5f, 1.0f); glVertex3f(lx2, ly2, 0.0f);
        glTexCoord2f(0.5f, 1.0f); glVertex3f(lx3, ly3, 0.0f);
        glTexCoord2f(0.5f, 0.0f); glVertex3f(lx4, ly4, 0.0f);
    glEnd();

    const float vx = (dx / leng) * half_w;
    const float vy = (dy / leng) * half_w;

    /* End cap at (x2, y2) */
    const float rx5 = lx1 + vx;
    const float ry5 = ly1 + vy;
    const float rx6 = lx2 + vx;
    const float ry6 = ly2 + vy;

    glBegin(GL_QUADS);
        glTexCoord2f(0.5f, 0.0f); glVertex3f(lx1, ly1, 0.0f);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(rx5, ry5, 0.0f);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(rx6, ry6, 0.0f);
        glTexCoord2f(0.5f, 1.0f); glVertex3f(lx2, ly2, 0.0f);
    glEnd();

    /* End cap at (x1, y1) */
    const float lcap5 = lx4 - vx;
    const float lcap6 = ly4 - vy;
    const float lcap7 = lx3 - vx;
    const float lcap8 = ly3 - vy;

    glBegin(GL_QUADS);
        glTexCoord2f(0.5f, 0.0f); glVertex3f(lx4,   ly4,   0.0f);
        glTexCoord2f(0.5f, 1.0f); glVertex3f(lx3,   ly3,   0.0f);
        glTexCoord2f(1.0f, 1.0f); glVertex3f(lcap7, lcap8, 0.0f);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(lcap5, lcap6, 0.0f);
    glEnd();

    gl2d_reset_color();
}

void glPutPixel(int x1, int y1, GLuint color)
{
    glDisable(GL_TEXTURE_2D);
    gl2d_set_color(color);

    glBegin(GL_POINTS);
        glVertex2i(x1, y1);
    glEnd();

    glEnable(GL_TEXTURE_2D);
    gl2d_reset_color();
}

void glLine(int x1, int y1, int x2, int y2, GLuint color)
{
    glDisable(GL_TEXTURE_2D);
    gl2d_set_color(color);

    glBegin(GL_LINES);
        glVertex2i(x1, y1);
        glVertex2i(x2, y2);
    glEnd();

    glEnable(GL_TEXTURE_2D);
    gl2d_reset_color();
}

void glLineGradient(int x1, int y1, int x2, int y2, GLuint color1, GLuint color2)
{
    glDisable(GL_TEXTURE_2D);

    glBegin(GL_LINES);
        gl2d_set_color(color1); glVertex2i(x1, y1);
        gl2d_set_color(color2); glVertex2i(x2, y2);
    glEnd();

    glEnable(GL_TEXTURE_2D);
    gl2d_reset_color();
}

void glBox(int x1, int y1, int x2, int y2, GLuint color)
{
    glDisable(GL_TEXTURE_2D);
    gl2d_set_color(color);

    glBegin(GL_LINE_STRIP);
        glVertex2i(x1, y1);
        glVertex2i(x2, y1);
        glVertex2i(x2, y2);
        glVertex2i(x1, y2);
        glVertex2i(x1, y1);
    glEnd();

    glEnable(GL_TEXTURE_2D);
    gl2d_reset_color();
}

void glBoxFilled(int x1, int y1, int x2, int y2, GLuint color)
{
    glDisable(GL_TEXTURE_2D);
    gl2d_set_color(color);

    x2++;
    y2++;

    glBegin(GL_QUADS);
        glVertex2i(x1, y1);
        glVertex2i(x1, y2);
        glVertex2i(x2, y2);
        glVertex2i(x2, y1);
    glEnd();

    glEnable(GL_TEXTURE_2D);
    gl2d_reset_color();
}

void glBoxFilledGradient(int x1, int y1, int x2, int y2,
                         GLuint color1, GLuint color2,
                         GLuint color3, GLuint color4)
{
    glDisable(GL_TEXTURE_2D);

    x2++;
    y2++;

    glBegin(GL_QUADS);
        gl2d_set_color(color1); glVertex2i(x1, y1);
        gl2d_set_color(color2); glVertex2i(x1, y2);
        gl2d_set_color(color3); glVertex2i(x2, y2);
        gl2d_set_color(color4); glVertex2i(x2, y1);
    glEnd();

    glEnable(GL_TEXTURE_2D);
    gl2d_reset_color();
}

void glTriangle(int x1, int y1, int x2, int y2, int x3, int y3, GLuint color)
{
    glDisable(GL_TEXTURE_2D);
    gl2d_set_color(color);

    glBegin(GL_LINE_STRIP);
        glVertex2i(x1, y1);
        glVertex2i(x2, y2);
        glVertex2i(x3, y3);
        glVertex2i(x1, y1);
    glEnd();

    glEnable(GL_TEXTURE_2D);
    gl2d_reset_color();
}

void glTriangleFilled(int x1, int y1, int x2, int y2, int x3, int y3, GLuint color)
{
    glDisable(GL_TEXTURE_2D);
    gl2d_set_color(color);

    glBegin(GL_TRIANGLES);
        glVertex2i(x1, y1);
        glVertex2i(x2, y2);
        glVertex2i(x3, y3);
    glEnd();

    glEnable(GL_TEXTURE_2D);
    gl2d_reset_color();
}

void glTriangleFilledGradient(int x1, int y1, int x2, int y2, int x3, int y3,
                              GLuint color1, GLuint color2, GLuint color3)
{
    glDisable(GL_TEXTURE_2D);

    glBegin(GL_TRIANGLES);
        gl2d_set_color(color1); glVertex2i(x1, y1);
        gl2d_set_color(color2); glVertex2i(x2, y2);
        gl2d_set_color(color3); glVertex2i(x3, y3);
    glEnd();

    glEnable(GL_TEXTURE_2D);
    gl2d_reset_color();
}

/*
 * Ellipse rendering contributed by Michael "h4tt3n" Nissen.
 */
void glEllipse(int x, int y, int a, int b, int degrees, GLuint color)
{
    gl2d_draw_ellipse_shape(GL_LINE_LOOP, x, y, a, b, degrees, color);
}

void glEllipseFilled(int x, int y, int a, int b, int degrees, GLuint color)
{
    gl2d_draw_ellipse_shape(GL_TRIANGLE_FAN, x, y, a, b, degrees, color);
}

/******************************************************************************
 * SPRITES
 ******************************************************************************/

void glSprite(int x, int y, int flipmode, const glImage *spr)
{
    if (!spr)
    {
        return;
    }

    float u1, u2, v1, v2;
    gl2d_compute_uvs(spr, flipmode, &u1, &u2, &v1, &v2);
    gl2d_bind_texture(spr->textureID);

    gl2d_emit_sprite_quad(x, y, x + spr->width, y + spr->height, u1, u2, v1, v2);
}

void glSpriteScale(int x, int y, float scale, int flipmode, const glImage *spr)
{
    if (!spr)
    {
        return;
    }

    float u1, u2, v1, v2;
    gl2d_compute_uvs(spr, flipmode, &u1, &u2, &v1, &v2);
    gl2d_bind_texture(spr->textureID);

    glPushMatrix();
        glTranslatef((float)x, (float)y, 0.0f);
        glScalef(scale, scale, 1.0f);
        gl2d_emit_sprite_quad(0, 0, spr->width, spr->height, u1, u2, v1, v2);
    glPopMatrix();
}

void glSpriteRotate(int x, int y, int angle, int flipmode, const glImage *spr)
{
    if (!spr)
    {
        return;
    }

    const int hx = spr->width / 2;
    const int hy = spr->height / 2;

    float u1, u2, v1, v2;
    gl2d_compute_uvs(spr, flipmode, &u1, &u2, &v1, &v2);
    gl2d_bind_texture(spr->textureID);

    glPushMatrix();
        glTranslatef((float)x, (float)y, 0.0f);
        glRotatef((float)angle, 0.0f, 0.0f, 1.0f);
        gl2d_emit_sprite_quad(-hx, -hy, hx, hy, u1, u2, v1, v2);
    glPopMatrix();
}

void glSpriteRotateScale(int x, int y, int angle, float scale, int flipmode, const glImage *spr)
{
    if (!spr)
    {
        return;
    }

    const int hx = spr->width / 2;
    const int hy = spr->height / 2;

    float u1, u2, v1, v2;
    gl2d_compute_uvs(spr, flipmode, &u1, &u2, &v1, &v2);
    gl2d_bind_texture(spr->textureID);

    glPushMatrix();
        glTranslatef((float)x, (float)y, 0.0f);
        glScalef(scale, scale, 1.0f);
        glRotatef((float)angle, 0.0f, 0.0f, 1.0f);
        gl2d_emit_sprite_quad(-hx, -hy, hx, hy, u1, u2, v1, v2);
    glPopMatrix();
}

GLuint glLoadSpriteset(const char *filename,
                       glImage *sprite,
                       int width,
                       int height,
                       int numframes,
                       const unsigned int *texcoords,
                       GLuint filtermode)
{
    if (!sprite || !texcoords || numframes <= 0 || width <= 0 || height <= 0)
    {
        return 0;
    }

    GLuint textureID = 0;
    glGenTextures(1, &textureID);
    gl2d_bind_texture(textureID);

    if (!gl2d_load_texture_file(filename))
    {
        glDeleteTextures(1, &textureID);
        gCurrentTexture = 0;
        return 0;
    }

    gl2d_apply_texture_params(filtermode);

    const float inv_w = 1.0f / (float)width;
    const float inv_h = 1.0f / (float)height;

    for (int i = 0; i < numframes; i++)
    {
        const int j = i * 4;
        const unsigned int tx = texcoords[j];
        const unsigned int ty = texcoords[j + 1];
        const unsigned int tw = texcoords[j + 2];
        const unsigned int th = texcoords[j + 3];

        sprite[i].textureID = textureID;
        sprite[i].width     = (int)tw;
        sprite[i].height    = (int)th;
        sprite[i].u_off     = (float)tx * inv_w;
        sprite[i].v_off     = (float)ty * inv_h;
        sprite[i].u_width   = (float)tw * inv_w;
        sprite[i].v_height  = (float)th * inv_h;
    }

    return textureID;
}

GLuint glLoadSprite(const char *filename,
                    glImage *sprite,
                    int width,
                    int height,
                    GLuint filtermode)
{
    if (!sprite || width <= 0 || height <= 0)
    {
        return 0;
    }

    GLuint textureID = 0;
    glGenTextures(1, &textureID);
    gl2d_bind_texture(textureID);

    if (!gl2d_load_texture_file(filename))
    {
        glDeleteTextures(1, &textureID);
        gCurrentTexture = 0;
        return 0;
    }

    gl2d_apply_texture_params(filtermode);

    sprite->textureID = textureID;
    sprite->width     = width;
    sprite->height    = height;
    sprite->u_off     = 0.0f;
    sprite->v_off     = 0.0f;
    sprite->u_width   = 1.0f;
    sprite->v_height  = 1.0f;

    return textureID;
}
