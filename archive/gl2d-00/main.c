#include <stdio.h>
#include <math.h>
#include <GL/glfw.h>

#include "gl2d.h"

#define GAME_TITLE "gl2d test"
#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480

int main(int argc, char *argv[]) {

    int frame = 0;
    int finished = false;

    glScreenInit( GAME_TITLE, SCREEN_WIDTH, SCREEN_HEIGHT );
    glfwSwapInterval( 1 );

    while(!finished) {

        frame++;

        glClearScreen();

        glBlendMode(GL2D_GLOW);

        glLineGlow(0,0,SCREEN_WIDTH,SCREEN_HEIGHT,32,GL2D_RGBA(0,255,0,255));

        float TimeStart = glfwGetTime();
        while( (glfwGetTime() - TimeStart) < (1.0/60.0) ){};

        glfwSwapBuffers();

        // exit if ESC was pressed or window was closed
        finished=glfwGetKey(GLFW_KEY_ESC) | !glfwGetWindowParam(GLFW_OPENED);
    }

    glfwTerminate();

    return 0;
}
