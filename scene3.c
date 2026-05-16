/*!\file scene3.c
 * \brief Scène 3 : "La tempête" — grosses vagues, éclairs, ecume.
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

/* ---- débris flottants ---- */
#define N_DEBRIS 5

static GLuint _debris_pId = 0, _debris_cylId = 0;

typedef struct { float x, z, phase, speed, sx, sy, sz; } Debris;
static const Debris _debris[N_DEBRIS] = {
  { -1.5f,  2.0f, 0.0f, 1.3f, 0.08f, 1.2f, 0.08f },
  {  2.5f, -1.0f, 1.2f, 1.7f, 0.06f, 0.8f, 0.06f },
  { -3.0f, -2.5f, 2.5f, 2.1f, 0.10f, 1.5f, 0.10f },
  {  1.0f,  3.5f, 0.8f, 0.9f, 0.07f, 1.0f, 0.07f },
  { -0.5f, -3.8f, 3.7f, 1.5f, 0.09f, 0.6f, 0.09f },
};

/* ---- particules ---- */
#define N_SPRAY 300

static float  _spray_pos[N_SPRAY * 3];
static GLuint _spray_vao = 0, _spray_vbo = 0;
static GLuint _spray_pId = 0;

/* ---- helpers ---- */

static float randF(void) { return (float)rand() / (float)RAND_MAX; }

static void initSpray(void) {
  int i;
  for(i = 0; i < N_SPRAY; i++) {
    _spray_pos[i*3]   = (randF() - 0.5f) * 19.2f;
    _spray_pos[i*3+1] = randF() * 2.0f;
    _spray_pos[i*3+2] = (randF() - 0.5f) * 19.2f;
  }
  glGenVertexArrays(1, &_spray_vao);
  glGenBuffers(1, &_spray_vbo);
  glBindVertexArray(_spray_vao);
  glBindBuffer(GL_ARRAY_BUFFER, _spray_vbo);
  glBufferData(GL_ARRAY_BUFFER, N_SPRAY * 3 * sizeof(float), _spray_pos, GL_STATIC_DRAW);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
  glBindVertexArray(0);
}

void scene3(int state) {
  static float _tStart = -1.0f;
  float t, elapsed, progress;
  float camX, camY, camZ, camPos[3];
  int i;
  switch(state) {
  case GL4DH_INIT:
    _tStart = -1.0f;
    if(_water_pId == 0)
      _water_pId = gl4duCreateProgram("<vs>shaders/water.vs", "<fs>shaders/water.fs", NULL);
    if(_water_gridId == 0)
      _water_gridId = gl4dgGenGrid2df(128, 128);
    if(_spray_pId == 0)
      _spray_pId = gl4duCreateProgram("<vs>shaders/spray.vs", "<fs>shaders/spray.fs", NULL);
    if(_debris_pId == 0)
      _debris_pId = gl4duCreateProgram("<vs>shaders/tree.vs", "<fs>shaders/tree.fs", NULL);
    if(_debris_cylId == 0)
      _debris_cylId = gl4dgGenCylinderf(6, GL_TRUE);
    gl4duGenMatrix(GL_FLOAT, "modelMatrix");
    gl4duGenMatrix(GL_FLOAT, "viewMatrix");
    gl4duGenMatrix(GL_FLOAT, "projectionMatrix");
    initSpray();
    initNoiseTextures();
    return;
  case GL4DH_FREE:
    if(_spray_vao) { glDeleteVertexArrays(1, &_spray_vao); _spray_vao = 0; }
    if(_spray_vbo) { glDeleteBuffers(1, &_spray_vbo); _spray_vbo = 0; }
    return;
  case GL4DH_UPDATE_WITH_AUDIO:
    if(_tStart < 0.0f) _tStart = SDL_GetTicks() * 0.001f;
    return;
  default: /* GL4DH_DRAW */
    if(_tStart < 0.0f) _tStart = SDL_GetTicks() * 0.001f;
    t       = SDL_GetTicks() * 0.001f;
    elapsed  = t - _tStart;
    progress = elapsed / 20.0f;
    if(progress > 1.0f) progress = 1.0f;

    /* ---- éclairs: flashs ---- */
    float flash = 0.0f;
    if(fmodf(t, 2.7f) < 0.06f) flash = 1.0f;
    if(fmodf(t, 4.1f) < 0.04f) flash = 0.8f;
    if(fmodf(t, 1.9f) < 0.03f) flash = 0.6f;

    glEnable(GL_DEPTH_TEST);
    glClearColor(0.04f + flash * 0.4f, 0.04f + flash * 0.4f, 0.08f + flash * 0.5f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    /* caméra qui plonge de plus en plus près des vagues + tourne */
    camX = (9.0f - progress * 4.0f) * sinf(t * 0.35f);
    camZ = (9.0f - progress * 4.0f) * cosf(t * 0.35f);
    camY = 5.0f - progress * 3.0f;
    camPos[0] = camX; camPos[1] = camY; camPos[2] = camZ;

    /* ---- matrices communes ---- */
    gl4duBindMatrix("projectionMatrix");
    gl4duLoadIdentityf();
    gl4duFrustumf(-0.5f, 0.5f, -0.28125f, 0.28125f, 1.0f, 200.0f);

    gl4duBindMatrix("viewMatrix");
    gl4duLoadIdentityf();
    gl4duLookAtf(camX, camY, camZ, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);

    /* ---- rendu eau ---- */
    glUseProgram(_water_pId);
    gl4duBindMatrix("modelMatrix");
    gl4duLoadIdentityf();
    gl4duScalef(9.6f, 1.0f, 9.6f);
    gl4duSendMatrices();

    glUniform1f(glGetUniformLocation(_water_pId, "time"),       t);
    glUniform1f(glGetUniformLocation(_water_pId, "amplitude"),  1.7f);
    glUniform1f(glGetUniformLocation(_water_pId, "waveSpeed"),  2.0f);
    glUniform3f(glGetUniformLocation(_water_pId, "lightPos"),   0.0f, 12.0f, 0.0f);
    glUniform3f(glGetUniformLocation(_water_pId, "lightColor"),
                0.6f + flash, 0.65f + flash * 0.7f, 0.9f + flash * 0.5f);
    glUniform3fv(glGetUniformLocation(_water_pId, "camPos"), 1, camPos);
    glUniform3f(glGetUniformLocation(_water_pId, "fogColor"), 0.04f + flash * 0.4f, 0.04f + flash * 0.4f, 0.08f + flash * 0.5f);

    useNoiseTextures(_water_pId, 0);
    gl4dgDraw(_water_gridId);
    unuseNoiseTextures(0);

    /* ---- rendu des particules ---- */
    glUseProgram(_spray_pId);
    gl4duSendMatrices();
    glUniform1f(glGetUniformLocation(_spray_pId, "pointSize"), 5.0f);
    glUniform1f(glGetUniformLocation(_spray_pId, "time"), t);

    glEnable(GL_PROGRAM_POINT_SIZE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    glBindVertexArray(_spray_vao);
    glDrawArrays(GL_POINTS, 0, N_SPRAY);
    glBindVertexArray(0);

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glDisable(GL_PROGRAM_POINT_SIZE);

    /* ---- débris agités par les vagues ---- */
    glUseProgram(_debris_pId);
    glUniform3f(glGetUniformLocation(_debris_pId, "lightPos"),   0.0f, 12.0f, 0.0f);
    glUniform3f(glGetUniformLocation(_debris_pId, "lightColor"), 0.6f + flash, 0.65f + flash * 0.7f, 0.9f + flash * 0.5f);
    glUniform3fv(glGetUniformLocation(_debris_pId, "camPos"), 1, camPos);
    glUniform3f(glGetUniformLocation(_debris_pId, "objColor"), 0.36f, 0.20f, 0.09f);

    for(i = 0; i < N_DEBRIS; i++) {
      float bx   = _debris[i].x;
      float bz   = _debris[i].z;
      float by   = 0.5f * sinf(t * _debris[i].speed + _debris[i].phase);
      float tilt = 30.0f * sinf(t * _debris[i].speed + _debris[i].phase);
      gl4duBindMatrix("modelMatrix");
      gl4duLoadIdentityf();
      gl4duTranslatef(bx, by, bz);
      gl4duRotatef(90.0f, 0.0f, 0.0f, 1.0f);
      gl4duRotatef(t * _debris[i].speed * 40.0f + _debris[i].phase * 57.0f, 0.0f, 1.0f, 0.0f);
      gl4duRotatef(tilt, 1.0f, 0.0f, 0.0f);
      gl4duScalef(_debris[i].sx, _debris[i].sy, _debris[i].sz);
      gl4duSendMatrices();
      gl4dgDraw(_debris_cylId);
    }
    return;
  }
}
