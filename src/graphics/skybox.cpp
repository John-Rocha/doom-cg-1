#include "graphics/skybox.h"
#include "graphics/texture.h"
#include <cstdio>

// Tamanho do skybox (X/Z)
static const float SKYBOX_SIZE = 100.0f;
// Altura do skybox (Y) - alinhado com paredes (0 a 4)
static const float SKYBOX_HEIGHT = 4.0f;

void Skybox::init() {
    textureID = carregaTextura("assets/100.png");
    if (textureID == 0) {
        printf("ERRO: Falha ao carregar textura do skybox assets/100.png\n");
    }
}

void Skybox::draw(float camX, float camY, float camZ) {
    if (textureID == 0) return;

    glPushMatrix();
    // Transladar apenas em X e Z para acompanhar o jogador, mas manter Y fixo no chão (0)
    glTranslatef(camX, 0.0f, camZ);
    
    // Desabilitar escrita no Z-buffer e iluminação para o skybox 
    // (ele deve ser desenhado "no fundo" e sempre com cor total)
    glDepthMask(GL_FALSE);
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glColor3f(1.0f, 1.0f, 1.0f);

    float s = SKYBOX_SIZE;
    float h = SKYBOX_HEIGHT;
    float y0 = 0.0f;

    glBegin(GL_QUADS);

    // Face Frente (Z-)
    glTexCoord2f(1.0f / 4.0f, 1.0f / 3.0f); glVertex3f(-s, y0, -s);
    glTexCoord2f(2.0f / 4.0f, 1.0f / 3.0f); glVertex3f( s, y0, -s);
    glTexCoord2f(2.0f / 4.0f, 2.0f / 3.0f); glVertex3f( s,  h, -s);
    glTexCoord2f(1.0f / 4.0f, 2.0f / 3.0f); glVertex3f(-s,  h, -s);

    // Face Trás (Z+)
    glTexCoord2f(3.0f / 4.0f, 1.0f / 3.0f); glVertex3f( s, y0,  s);
    glTexCoord2f(4.0f / 4.0f, 1.0f / 3.0f); glVertex3f(-s, y0,  s);
    glTexCoord2f(4.0f / 4.0f, 2.0f / 3.0f); glVertex3f(-s,  h,  s);
    glTexCoord2f(3.0f / 4.0f, 2.0f / 3.0f); glVertex3f( s,  h,  s);

    // Face Esquerda (X-)
    glTexCoord2f(0.0f / 4.0f, 1.0f / 3.0f); glVertex3f(-s, y0,  s);
    glTexCoord2f(1.0f / 4.0f, 1.0f / 3.0f); glVertex3f(-s, y0, -s);
    glTexCoord2f(1.0f / 4.0f, 2.0f / 3.0f); glVertex3f(-s,  h, -s);
    glTexCoord2f(0.0f / 4.0f, 2.0f / 3.0f); glVertex3f(-s,  h,  s);

    // Face Direita (X+)
    glTexCoord2f(2.0f / 4.0f, 1.0f / 3.0f); glVertex3f( s, y0, -s);
    glTexCoord2f(3.0f / 4.0f, 1.0f / 3.0f); glVertex3f( s, y0,  s);
    glTexCoord2f(3.0f / 4.0f, 2.0f / 3.0f); glVertex3f( s,  h,  s);
    glTexCoord2f(2.0f / 4.0f, 2.0f / 3.0f); glVertex3f( s,  h, -s);

    // Face Topo (Y+)
    glTexCoord2f(1.0f / 4.0f, 2.0f / 3.0f); glVertex3f(-s,  h, -s);
    glTexCoord2f(2.0f / 4.0f, 2.0f / 3.0f); glVertex3f( s,  h, -s);
    glTexCoord2f(2.0f / 4.0f, 3.0f / 3.0f); glVertex3f( s,  h,  s);
    glTexCoord2f(1.0f / 4.0f, 3.0f / 3.0f); glVertex3f(-s,  h,  s);

    // Face Base (Y-)
    glTexCoord2f(1.0f / 4.0f, 0.0f / 3.0f); glVertex3f(-s, y0,  s);
    glTexCoord2f(2.0f / 4.0f, 0.0f / 3.0f); glVertex3f( s, y0,  s);
    glTexCoord2f(2.0f / 4.0f, 1.0f / 3.0f); glVertex3f( s, y0, -s);
    glTexCoord2f(1.0f / 4.0f, 1.0f / 3.0f); glVertex3f(-s, y0, -s);

    glEnd();

    // Restaurar estados
    glEnable(GL_LIGHTING);
    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
    glPopMatrix();
}
