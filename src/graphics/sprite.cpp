#include "graphics/sprite.h"
#include <cmath>
#include <cstdio>

Sprite::Sprite(float _x, float _y, float _z, float _w, float _h, GLuint _tex)
    : x(_x), y(_y), z(_z), width(_w), height(_h), textureID(_tex)
{
}

void Sprite::draw(float camYaw) {
    if (textureID == 0) return;

    glPushMatrix();
    glTranslatef(x, y, z);

    // Billboarding: rotacionar para encarar a câmera
    // O camYaw geralmente é a rotação da câmera. O objeto deve ter a rotação oposta ou ajustada.
    // Em muitos sistemas FPS simples, apenas rotacionar no Y (Yaw) invertido funciona.
    // camYaw vem em graus.
    
    // Ajuste: 90.0f ou -90.0f pode ser necessário dependendo da orientação original do quad.
    // Assumindo quad no plano XY ou Z.
    // Vamos testar: glRotatef(rotation, 0, 1, 0).
    
    // O ângulo da câmera 'yaw' é onde a câmera está olhando.
    // Queremos que o sprite olhe PARA a câmera.
    // Se a câmera gira para a direita (yaw aumenta), o sprite deve parecer girar para a esquerda em relação ao mundo?
    // Na verdade, o sprite deve ter a MESMA rotação da câmera + 180 (para ficar de frente) ou algo assim.
    // Mas geralmente simplifica-se usando a matriz de view inversa.
    // Mas aqui vamos usar o ângulo passado.
    
    glRotatef(90.0f - camYaw, 0.0f, 1.0f, 0.0f);

    glDisable(GL_CULL_FACE); // [NEW] Ensure backface culling doesn't hide it

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, textureID);
    
    // Habilitar alpha test para transparência (recorte)
    glEnable(GL_ALPHA_TEST);
    glAlphaFunc(GL_GREATER, 0.1f);
    
    // Ou blending? Doom sprites usam recorte (alpha test) geralmente, mas blending fica mais suave se a textura tiver alpha parcial.
    // Vamos usar Blending para garantir qualidade se for PNG.
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Desabilitar write no depth mask se for transparente? 
    // Pra sprite opaco/recortado, depth mask true é melhor.
    // Pra sprite semi-transparente, depth mask false.
    // Vamos assumir recorte (alpha test + depth mask true) pra evitar problemas de ordem de desenho,
    // mas deixar blend ativado.
    
    glColor3f(1.0f, 1.0f, 1.0f);

    float hw = width * 0.5f;

    // Desenhando quad centralizado no X, e com base no Y (pé do sprite no y=0 local)
    // Se y local é 0, e transladamos para y do mundo.
    glBegin(GL_QUADS);
    
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-hw, height, 0.0f); // Top Left
    glTexCoord2f(1.0f, 1.0f); glVertex3f( hw, height, 0.0f); // Top Right
    glTexCoord2f(1.0f, 0.0f); glVertex3f( hw, 0.0f,   0.0f); // Bottom Right
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-hw, 0.0f,   0.0f); // Bottom Left

    glEnd();

    glDisable(GL_BLEND);
    glDisable(GL_ALPHA_TEST);
    glEnable(GL_CULL_FACE); // [NEW] Restore
    glPopMatrix();
}
