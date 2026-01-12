#ifndef SKYBOX_H
#define SKYBOX_H

#include "common_gl.h"

class Skybox {
public:
    void init();
    void draw(float camX, float camY, float camZ);

private:
    GLuint textureID;
};

#endif
