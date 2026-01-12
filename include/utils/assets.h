#pragma once
#include "common_gl.h"

struct GameAssets
{
    // texturas
    GLuint texChao = 0;
    GLuint texParede = 0;
    GLuint texSangue = 0;
    GLuint texLava = 0;
    GLuint texChaoInterno = 0;
    GLuint texParedeInterna = 0;
    GLuint texTeto = 0;

    // sprites
    GLuint texEnemy = 0;
    GLuint texItem = 0;
    GLuint texDecor = 0;

    // shaders
    GLuint progSangue = 0;
    GLuint progLava = 0;
};

bool loadAssets(GameAssets &a);
