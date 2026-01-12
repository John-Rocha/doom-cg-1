#include "core/game.h"
#include "utils/assets.h"
#include "level/level.h"
#include "core/config.h"

#include "core/camera.h"
#include "input/input.h"
#include "graphics/drawlevel.h"
#include "core/movement.h"
#include "graphics/skybox.h"
#include "graphics/sprite.h" // [NEW]

#include "common_gl.h"

#include <cmath>
#include <vector> // [NEW]

GLuint texChao;
GLuint texParede;
GLuint texSangue;
GLuint texLava;
GLuint texChaoInterno;
GLuint texParedeInterna;
GLuint texTeto;

GLuint progSangue;
GLuint progLava;

float tempo = 0.0f;

static GameAssets gAssets;
Level gLevel;
static Skybox gSkybox;
static std::vector<Sprite> gSprites; // [NEW]

static void setupIndoorLightOnce()
{
    glEnable(GL_LIGHT1);

    // Lâmpada branca azulada (fria)
    GLfloat lampDiffuse[] = {1.7f, 1.7f, 1.8f, 1.0f};

    GLfloat lampSpecular[] = {0, 0, 0, 1.0f};

    // Ambient frio 
    GLfloat lampAmbient[] = {0.98f, 0.99f, 1.41f, 1.0f};

    glLightfv(GL_LIGHT1, GL_DIFFUSE, lampDiffuse);
    glLightfv(GL_LIGHT1, GL_SPECULAR, lampSpecular);
    glLightfv(GL_LIGHT1, GL_AMBIENT, lampAmbient);

    // Atenuação
    glLightf(GL_LIGHT1, GL_CONSTANT_ATTENUATION, 0.6f);
    glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, 0.06f);
    glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION, 0.02f);

    glDisable(GL_LIGHT1);
}

static void setupSunLightOnce()
{
    glEnable(GL_LIGHT0);

    // Ambiente global
    GLfloat sceneAmbient[] = {0.45f, 0.30f, 0.25f, 1.0f};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, sceneAmbient);

    // Cor do sol
    GLfloat sunDiffuse[] = {1.4f, 0.55f, 0.30f, 1.0f};
    GLfloat sunSpecular[] = {0.0f, 0.0f, 0.0f, 1.0f}; // sem brilho especular por enquanto
    glLightfv(GL_LIGHT0, GL_DIFFUSE, sunDiffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, sunSpecular);

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
}

static void setSunDirectionEachFrame()
{
    // direção DE ONDE a luz vem (mundo). w=0 => direcional
    GLfloat sunDir[] = {0.3f, 1.0f, 0.2f, 0.0f};
    glLightfv(GL_LIGHT0, GL_POSITION, sunDir);
}

bool gameInit(const char *mapPath)
{
    glEnable(GL_LIGHTING);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_TEXTURE_2D);
    glClearColor(0.05f, 0.05f, 0.1f, 1.0f);

    setupSunLightOnce();
    setupIndoorLightOnce();

    if (!loadAssets(gAssets))
        return false;

    // Skybox init
    gSkybox.init();
    
    // Init Sprites (cubos 3D texturizados)
    gSprites.clear();
    // Map: 35x31, TILE=4.0
    // offsetX=-70, offsetZ=-62
    // Spawn: Grid(17,5) = World(0.0, -40.0)
    // Player eye at Y=1.5

    // Enemy cube (540.png) - 1 tile ao norte do spawn
    // Grid(17, 6) -> World(0, -36)
    // Size 2.0 para presença intimidadora
    gSprites.push_back(Sprite(0.0f, 0.0f, -36.0f, 2.0f, gAssets.texEnemy));

    // Item cube (100.png) - 2 tiles a oeste do spawn
    // Grid(15, 5) -> World(-8, -40)
    // Size 0.8 para item coletável pequeno
    gSprites.push_back(Sprite(-8.0f, 0.0f, -40.0f, 0.8f, gAssets.texItem));

    // Decorative cube (081.png) - 2 tiles a leste do spawn
    // Grid(19, 5) -> World(8, -40)
    // Size 1.2 para decoração visível
    gSprites.push_back(Sprite(8.0f, 0.0f, -40.0f, 1.2f, gAssets.texDecor));

    texChao = gAssets.texChao;
    texParede = gAssets.texParede;
    texSangue = gAssets.texSangue;
    texLava = gAssets.texLava;
    texChaoInterno = gAssets.texChaoInterno;
    texParedeInterna = gAssets.texParedeInterna;
    texTeto = gAssets.texTeto;

    progSangue = gAssets.progSangue;
    progLava = gAssets.progLava;

    if (!loadLevel(gLevel, mapPath, GameConfig::TILE_SIZE))
        return false;

    applySpawn(gLevel, camX, camZ);
    camY = GameConfig::PLAYER_EYE_Y;

    glutKeyboardFunc(keyboard);
    glutKeyboardUpFunc(keyboardUp);
    glutPassiveMotionFunc(mouseMotion);
    glutSetCursor(GLUT_CURSOR_NONE);

    return true;
}

void gameUpdate(float dt)
{
    // tempo global pros shaders (lava/sangue)
    tempo += dt;

    atualizaMovimento();
}

void gameRender()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    float radYaw = yaw * 3.14159265f / 180.0f;
    float radPitch = pitch * 3.14159265f / 180.0f;

    float dirX = cosf(radPitch) * sinf(radYaw);
    float dirY = sinf(radPitch);
    float dirZ = -cosf(radPitch) * cosf(radYaw);

    gluLookAt(
        camX, camY, camZ,
        camX + dirX, camY + dirY, camZ + dirZ,
        0.0f, 1.0f, 0.0f);

    setSunDirectionEachFrame();

    // Draw Skybox first
    gSkybox.draw(camX, camY, camZ);

    drawLevel(gLevel.map);

    // Draw 3D cube sprites com billboard (sempre voltados para a câmera)
    for (size_t i = 0; i < gSprites.size(); i++) {
        gSprites[i].draw(camX, camY, camZ);
    }

    glutSwapBuffers();
}
