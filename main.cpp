// #include <GL/glew.h> removed (in common_gl.h)
#include "common_gl.h"
#include <cstdio>

#include "core/app.h"
#include "core/window.h"
#include "core/game.h"

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(janelaW, janelaH);
    glutCreateWindow("Um dia vai ser DOOM");

#ifndef __APPLE__
    GLenum err = glewInit();
    if (err != GLEW_OK)
    {
        std::printf("Erro GLEW: %s\n", glewGetErrorString(err));
        return 1;
    }
#endif

    appInit();

    if (!gameInit("maps/map1.txt"))
        return 1;

    glutMainLoop();
    return 0;
}
