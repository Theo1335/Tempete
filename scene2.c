/*!\file scene2.c
 * \brief Scène 2 : mer agitée, ciel qui s'assombrit.
 *        Caméra qui descend vers l'eau, lumière froide qui tourne.
 */

#include <GL4D/gl4dh.h>
#include <GL4D/gl4du.h>
#include <GL4D/gl4dg.h>
#include <SDL2/SDL.h>
#include <SDL_opengl.h>
#include <math.h>
#include "noise.h"

static GLuint _gridId = 0;
static GLuint _pId = 0;
static float  _tStart = -1.0f;

void scene2(int state) {
  float t, elapsed, progress;
  float camX, camY, camZ;
  float camPos[3];
  switch(state) {
  case GL4DH_INIT:
    _tStart = -1.0f;
    if(_pId == 0)
      _pId = gl4duCreateProgram("<vs>shaders/water.vs", "<fs>shaders/water.fs", NULL);
    if(_gridId == 0)
      _gridId = gl4dgGenGrid2df(128, 128);
    gl4duGenMatrix(GL_FLOAT, "modelMatrix");
    gl4duGenMatrix(GL_FLOAT, "viewMatrix");
    gl4duGenMatrix(GL_FLOAT, "projectionMatrix");
    initNoiseTextures();
    return;
  case GL4DH_FREE:
    return;
  case GL4DH_UPDATE_WITH_AUDIO:
    if(_tStart < 0.0f) _tStart = SDL_GetTicks() * 0.001f;
    return;
  default: /* GL4DH_DRAW */
    if(_tStart < 0.0f) _tStart = SDL_GetTicks() * 0.001f;
    t       = SDL_GetTicks() * 0.001f;
    elapsed = t - _tStart;
    /* progress 0->1 sur 12 secondes */
    progress = elapsed / 12.0f;
    if(progress > 1.0f) progress = 1.0f;

    /* caméra qui descend et se rapproche de l'eau en spirale */
    camX = (7.0f - progress * 2.0f) * sinf(t * 0.25f);
    camZ = (7.0f - progress * 2.0f) * cosf(t * 0.25f);
    camY = 3.5f - progress * 1.8f;
    camPos[0] = camX; camPos[1] = camY; camPos[2] = camZ;

    /* ciel qui s'assombrit progressivement */
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.45f  - progress * 0.27f,
                 0.65f  - progress * 0.47f,
                 0.95f  - progress * 0.67f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glUseProgram(_pId);

    gl4duBindMatrix("projectionMatrix");
    gl4duLoadIdentityf();
    gl4duFrustumf(-0.5f, 0.5f, -0.28125f, 0.28125f, 1.0f, 200.0f);

    gl4duBindMatrix("viewMatrix");
    gl4duLoadIdentityf();
    gl4duLookAtf(camX, camY, camZ, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);

    gl4duBindMatrix("modelMatrix");
    gl4duLoadIdentityf();
    gl4duScalef(9.6f, 1.0f, 9.6f);
    gl4duSendMatrices();

    glUniform1f(glGetUniformLocation(_pId, "time"),      t);
    glUniform1f(glGetUniformLocation(_pId, "amplitude"), 1.1f);
    glUniform1f(glGetUniformLocation(_pId, "waveSpeed"), 1.4f);

    /* lumière froide qui tourne de plus en plus vite */
    glUniform3f(glGetUniformLocation(_pId, "lightPos"), 8.0f * cosf(t * (0.3f + progress * 0.4f)), 8.0f, 8.0f * sinf(t * (0.3f + progress * 0.4f)));
    glUniform3f(glGetUniformLocation(_pId, "lightColor"), 0.7f - progress * 0.2f, 0.75f - progress * 0.2f, 0.9f);
    glUniform3fv(glGetUniformLocation(_pId, "camPos"), 1, camPos);
    glUniform3f(glGetUniformLocation(_pId, "fogColor"), 0.45f - progress * 0.27f, 0.65f - progress * 0.47f, 0.95f - progress * 0.67f);

    useNoiseTextures(_pId, 0);
    gl4dgDraw(_gridId);
    unuseNoiseTextures(0);
    return;
  }
}
