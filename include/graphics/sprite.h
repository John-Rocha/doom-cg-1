#ifndef SPRITE_H
#define SPRITE_H

#include "common_gl.h"

class Sprite {
public:
    float x, y, z;
    float size;  // tamanho do cubo
    GLuint textureID;

    Sprite(float x, float y, float z, float size, GLuint tex);
    void draw(float camX, float camY, float camZ);  // precisa da posição da câmera para billboard
};

#endif
