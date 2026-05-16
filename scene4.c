/*!\file scene4.c
 * \brief Scène 4 : "Le calme après la tempête" — mer apaisée.
 *        Caméra qui remonte lentement vers le ciel.
 */

#include <GL4D/gl4dh.h>
#include <GL4D/gl4du.h>
#include <GL4D/gl4dg.h>
#include <SDL2/SDL.h>
#include <SDL_opengl.h>
#include <stdlib.h>
#include <math.h>
#include "noise.h"

static GLuint _water_pId = 0;
static GLuint _water_gridId = 0;

static GLuint _cylId    = 0;
static GLuint _plankId  = 0;
static GLuint _tree_pId = 0;

static float  _tStart = -1.0f;

void scene4(int state) {
  float t, elapsed, progress;
  float camX, camY, camZ, camPos[3];
  switch(state) {
  case GL4DH_INIT:
    _tStart = -1.0f;
    if(_water_pId == 0)
      _water_pId = gl4duCreateProgram("<vs>shaders/water.vs", "<fs>shaders/water.fs", NULL);
    if(_water_gridId == 0)
      _water_gridId = gl4dgGenGrid2df(128, 128);
    if(_tree_pId == 0)
      _tree_pId = gl4duCreateProgram("<vs>shaders/tree.vs", "<fs>shaders/tree.fs", NULL);
    if(_cylId == 0)
      _cylId = gl4dgGenCylinderf(5, GL_TRUE);
    if(_plankId == 0)
      _plankId = gl4dgGenCylinderf(6, GL_TRUE);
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
    t        = SDL_GetTicks() * 0.001f;
    elapsed  = t - _tStart;
    progress = elapsed / 18.0f;
    if(progress > 1.0f) progress = 1.0f;

    /* caméra qui remonte lentement du ras de l'eau vers le ciel */
    camX = 5.0f * sinf(t * 0.08f);
    camZ = 5.0f * cosf(t * 0.08f);
    camY = 1.5f + progress * 6.0f;
    camPos[0] = camX; camPos[1] = camY; camPos[2] = camZ;

    /* ciel nocturne : bleu très sombre */
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.01f, 0.01f, 0.06f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    /* ---- matrices communes ---- */
    gl4duBindMatrix("projectionMatrix");
    gl4duLoadIdentityf();
    gl4duFrustumf(-0.5f, 0.5f, -0.28125f, 0.28125f, 1.0f, 200.0f);

    gl4duBindMatrix("viewMatrix");
    gl4duLoadIdentityf();
    gl4duLookAtf(camX, camY, camZ,
                 0.0f, 0.0f, 0.0f,
                 0.0f, 1.0f, 0.0f);

    /* ---- eau très calme ---- */
    glUseProgram(_water_pId);
    gl4duBindMatrix("modelMatrix");
    gl4duLoadIdentityf();
    gl4duScalef(9.6f, 1.0f, 9.6f);
    gl4duSendMatrices();

    glUniform1f(glGetUniformLocation(_water_pId, "time"),      t);
    glUniform1f(glGetUniformLocation(_water_pId, "amplitude"), 0.3f);
    glUniform1f(glGetUniformLocation(_water_pId, "waveSpeed"), 0.4f);
    /* lumière froide et douce */
    glUniform3f(glGetUniformLocation(_water_pId, "lightPos"),   3.0f, 15.0f, 3.0f);
    glUniform3f(glGetUniformLocation(_water_pId, "lightColor"), 0.6f, 0.65f, 0.9f);
    glUniform3fv(glGetUniformLocation(_water_pId, "camPos"), 1, camPos);
    glUniform3f(glGetUniformLocation(_water_pId, "fogColor"), 0.01f, 0.01f, 0.06f);

    useNoiseTextures(_water_pId, 0);
    gl4dgDraw(_water_gridId);
    unuseNoiseTextures(0);

    /* ---- tronc couché sur l'eau ---- */
    glUseProgram(_tree_pId);
    glUniform3f(glGetUniformLocation(_tree_pId, "lightPos"),   3.0f, 15.0f, 3.0f);
    glUniform3f(glGetUniformLocation(_tree_pId, "lightColor"), 0.6f, 0.65f, 0.9f);
    glUniform3fv(glGetUniformLocation(_tree_pId, "camPos"), 1, camPos);
    glUniform3f(glGetUniformLocation(_tree_pId, "objColor"), 0.36f, 0.20f, 0.09f);

    gl4duBindMatrix("modelMatrix");
    gl4duLoadIdentityf();
    gl4duTranslatef(0.5f, 0.07f, 1.0f);
    gl4duRotatef(90.0f, 0.0f, 0.0f, 1.0f);
    gl4duRotatef(20.0f, 0.0f, 1.0f, 0.0f);
    gl4duScalef(0.12f, 1.4f, 0.12f);
    gl4duSendMatrices();
    gl4dgDraw(_cylId);

    /* ---- planche qui dérive lentement ---- */
    {
      float driftX = 1.8f * sinf(t * 0.07f);
      float driftZ = 1.8f * cosf(t * 0.05f);
      float bobY   = 0.04f * sinf(t * 0.9f) + 0.06f;
      gl4duLoadIdentityf();
      gl4duTranslatef(driftX, bobY, driftZ);
      gl4duRotatef(90.0f, 0.0f, 0.0f, 1.0f);
      gl4duRotatef(t * 4.0f, 0.0f, 1.0f, 0.0f);
      gl4duScalef(0.07f, 0.9f, 0.07f);
      gl4duSendMatrices();
      gl4dgDraw(_plankId);
    }
    return;
  }
}
