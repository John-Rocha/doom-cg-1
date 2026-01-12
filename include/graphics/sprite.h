#ifndef SPRITE_H
#define SPRITE_H

#include "common_gl.h"

class Sprite {
public:
    float x, y, z;
    float width, height;
    GLuint textureID;

    Sprite(float x, float y, float z, float w, float h, GLuint tex);
    void draw(float camYaw);
};

#endif
