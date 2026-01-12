#include "graphics/sprite.h"
#include <cmath>

Sprite::Sprite(float _x, float _y, float _z, float _size, GLuint _tex)
    : x(_x), y(_y), z(_z), size(_size), textureID(_tex)
{
}

void Sprite::draw(float camX, float camY, float camZ) {
    if (textureID == 0) return;

    // Save lighting state and disable it for sprites (fullbright)
    GLboolean lightingWasEnabled = glIsEnabled(GL_LIGHTING);
    glDisable(GL_LIGHTING);

    glPushMatrix();
    // Posiciona o cubo: centro do cubo fica em (x, y + size/2, z)
    glTranslatef(x, y + size * 0.5f, z);

    // Billboard rotation: cubo sempre olha para a câmera
    // Calcula vetor do sprite para a câmera no plano XZ
    float dx = camX - x;
    float dz = camZ - z;

    // Calcula ângulo em radianos e converte para graus
    // atan2 retorna ângulo no sentido anti-horário a partir do eixo +X
    // Precisamos ajustar para que o cubo fique de frente para a câmera
    float angleRad = atan2f(dx, dz);
    float angleDeg = angleRad * 180.0f / 3.14159265f;

    // Rotaciona o cubo no eixo Y para olhar para a câmera
    glRotatef(angleDeg, 0.0f, 1.0f, 0.0f);

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, textureID);

    // Enable alpha test for transparency
    glEnable(GL_ALPHA_TEST);
    glAlphaFunc(GL_GREATER, 0.1f);

    // Enable blending for smooth edges
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Full white color for proper texture display
    glColor3f(1.0f, 1.0f, 1.0f);

    float hs = size * 0.5f; // half size

    // Desenha um cubo 3D texturizado (todas as 6 faces)
    glBegin(GL_QUADS);

    // Face frontal (+Z)
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-hs, -hs,  hs);
    glTexCoord2f(1.0f, 0.0f); glVertex3f( hs, -hs,  hs);
    glTexCoord2f(1.0f, 1.0f); glVertex3f( hs,  hs,  hs);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-hs,  hs,  hs);

    // Face traseira (-Z)
    glNormal3f(0.0f, 0.0f, -1.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-hs, -hs, -hs);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(-hs,  hs, -hs);
    glTexCoord2f(0.0f, 1.0f); glVertex3f( hs,  hs, -hs);
    glTexCoord2f(0.0f, 0.0f); glVertex3f( hs, -hs, -hs);

    // Face superior (+Y)
    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-hs,  hs, -hs);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-hs,  hs,  hs);
    glTexCoord2f(1.0f, 0.0f); glVertex3f( hs,  hs,  hs);
    glTexCoord2f(1.0f, 1.0f); glVertex3f( hs,  hs, -hs);

    // Face inferior (-Y)
    glNormal3f(0.0f, -1.0f, 0.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(-hs, -hs, -hs);
    glTexCoord2f(0.0f, 1.0f); glVertex3f( hs, -hs, -hs);
    glTexCoord2f(0.0f, 0.0f); glVertex3f( hs, -hs,  hs);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-hs, -hs,  hs);

    // Face direita (+X)
    glNormal3f(1.0f, 0.0f, 0.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f( hs, -hs, -hs);
    glTexCoord2f(1.0f, 1.0f); glVertex3f( hs,  hs, -hs);
    glTexCoord2f(0.0f, 1.0f); glVertex3f( hs,  hs,  hs);
    glTexCoord2f(0.0f, 0.0f); glVertex3f( hs, -hs,  hs);

    // Face esquerda (-X)
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-hs, -hs, -hs);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-hs, -hs,  hs);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(-hs,  hs,  hs);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-hs,  hs, -hs);

    glEnd();

    glDisable(GL_BLEND);
    glDisable(GL_ALPHA_TEST);
    glPopMatrix();

    // Restore lighting state
    if (lightingWasEnabled) {
        glEnable(GL_LIGHTING);
    }
}
