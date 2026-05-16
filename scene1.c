/*!\file scene1.c
 * \brief Scène 1 : mer calme, caméra qui orbite lentement.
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
static GLuint _raftPId = 0;
static GLuint _raftCylId = 0;

void scene1(int state) {
  float t, camX, camZ, camY;
  float camPos[3];
  switch(state) {
  case GL4DH_INIT:
    if(_pId == 0)
      _pId = gl4duCreateProgram("<vs>shaders/water.vs", "<fs>shaders/water.fs", NULL);
    if(_gridId == 0)
      _gridId = gl4dgGenGrid2df(128, 128);
    if(_raftPId == 0)
      _raftPId = gl4duCreateProgram("<vs>shaders/tree.vs", "<fs>shaders/tree.fs", NULL);
    if(_raftCylId == 0)
      _raftCylId = gl4dgGenCylinderf(6, GL_TRUE);
    gl4duGenMatrix(GL_FLOAT, "modelMatrix");
    gl4duGenMatrix(GL_FLOAT, "viewMatrix");
    gl4duGenMatrix(GL_FLOAT, "projectionMatrix");
    initNoiseTextures();
    return;
  case GL4DH_FREE:
    return;
  case GL4DH_UPDATE_WITH_AUDIO:
    return;
  default: /* GL4DH_DRAW */
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.45f, 0.65f, 0.95f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    t = SDL_GetTicks() * 0.001f;

    camX = 8.5f * sinf(t * 0.18f);
    camZ = 8.5f * cosf(t * 0.18f);
    camY = 3.5f + 1.0f * sinf(t * 0.12f);
    camPos[0] = camX; camPos[1] = camY; camPos[2] = camZ;

    glUseProgram(_pId);

    gl4duBindMatrix("projectionMatrix");
    gl4duLoadIdentityf();
    gl4duFrustumf(-0.5f, 0.5f, -0.28125f, 0.28125f, 1.0f, 200.0f);

    gl4duBindMatrix("viewMatrix");
    gl4duLoadIdentityf();
    gl4duLookAtf(camX, camY, camZ,
                 0.0f, 0.0f, 0.0f,
                 0.0f, 1.0f, 0.0f);

    gl4duBindMatrix("modelMatrix");
    gl4duLoadIdentityf();
    gl4duScalef(9.6f, 1.0f, 9.6f);
    gl4duSendMatrices();

    glUniform1f(glGetUniformLocation(_pId, "time"),       t);
    glUniform1f(glGetUniformLocation(_pId, "amplitude"),  0.4f);
    glUniform1f(glGetUniformLocation(_pId, "waveSpeed"),  1.0f);
    glUniform3f(glGetUniformLocation(_pId, "lightPos"),
                6.0f * cosf(t * 0.1f), 10.0f, 6.0f * sinf(t * 0.1f));
    glUniform3f(glGetUniformLocation(_pId, "lightColor"), 1.0f, 0.95f, 0.85f);
    glUniform3fv(glGetUniformLocation(_pId, "camPos"), 1, camPos);
    glUniform3f(glGetUniformLocation(_pId, "fogColor"), 0.45f, 0.65f, 0.95f);

    useNoiseTextures(_pId, 0);
    gl4dgDraw(_gridId);
    unuseNoiseTextures(0);

    /* ---- radeau : 4 rondins côte à côte ---- */
    {
      int k;
      float bobY = 0.05f * sinf(t * 0.6f);
      glUseProgram(_raftPId);
      glUniform3f(glGetUniformLocation(_raftPId, "lightPos"), 6.0f * cosf(t * 0.1f), 10.0f, 6.0f * sinf(t * 0.1f));
      glUniform3f(glGetUniformLocation(_raftPId, "lightColor"), 1.0f, 0.95f, 0.85f);
      glUniform3fv(glGetUniformLocation(_raftPId, "camPos"), 1, camPos);
      glUniform3f(glGetUniformLocation(_raftPId, "objColor"), 0.36f, 0.20f, 0.09f);
      for(k = 0; k < 5; k++) {
        gl4duBindMatrix("modelMatrix");
        gl4duLoadIdentityf();
        gl4duTranslatef(-0.4f + k * 0.2f, bobY, 0.0f);
        gl4duRotatef(90.0f, 1.0f, 0.0f, 0.0f); /* allongé le long de Z */
        gl4duScalef(0.09f, 0.8f, 0.09f);
        gl4duSendMatrices();
        gl4dgDraw(_raftCylId);
      }
    }
    return;
  }
}
