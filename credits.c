/*!\file credits.c
 * \brief Scène finale : écran de crédits défilant.
 */

#include <stdio.h>
#include <assert.h>
#include <GL4D/gl4du.h>
#include <GL4D/gl4dg.h>
#include <GL4D/gl4dh.h>
#include <SDL2/SDL.h>
#include <SDL_opengl.h>
#include <SDL_ttf.h>
#include <math.h>


static GLuint _pId      = 0;
static GLuint _quad     = 0;
static GLuint _texId    = 0;
static float  _t0       = -1.0f;

static TTF_Font *openFont(int size) {
  static const char *paths[] = {
    "/opt/local/share/fonts/dejavu-fonts-ttf/DejaVuSans.ttf",
    "/System/Library/Fonts/Supplemental/Arial.ttf",
    "/Library/Fonts/Arial.ttf",
    "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
    "/usr/share/fonts/dejavu/DejaVuSans.ttf",
    NULL
  };
  TTF_Font *f;
  int i;
  for(i = 0; paths[i]; i++)
    if((f = TTF_OpenFont(paths[i], size))) return f;
  fprintf(stderr, "credits: aucune police trouvée\n");
  return NULL;
}

static void initText(void) {
  static int ttfReady = 0;
  SDL_Color  color = {255, 220, 100, 255};
  SDL_Surface *d, *s;
  TTF_Font *font;

  if(!ttfReady) {
    if(TTF_Init() == -1) {
      fprintf(stderr, "TTF_Init: %s\n", TTF_GetError());
      return;
    }
    ttfReady = 1;
  }

  font = openFont(100);
  if(!font) return;

  d = TTF_RenderUTF8_Blended_Wrapped(font,
    "\nTempête\n\n"
    "démo 64k\n\n"
    "Réalisé par\n"
    "Massenya Théo\n\n"
    "Groupe : L3-Y UP8\n"
    "Année  : 2025-2026\n\n"
    "Musique : J.S. Bach — BWV 849\n"
    "GL4Dummies\n",
    color, 1800);

  if(!d) { TTF_CloseFont(font); return; }

  s = SDL_CreateRGBSurfaceWithFormat(0, d->w, d->h, 32, SDL_PIXELFORMAT_RGBA32);
  assert(s);
  SDL_BlitSurface(d, NULL, s, NULL);
  SDL_FreeSurface(d);

  if(_texId == 0) glGenTextures(1, &_texId);
  glBindTexture(GL_TEXTURE_2D, _texId);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, s->w, s->h, 0, GL_RGBA, GL_UNSIGNED_BYTE, s->pixels);
  glBindTexture(GL_TEXTURE_2D, 0);

  SDL_FreeSurface(s);
  TTF_CloseFont(font);
}

void credits(int state) {
  float t, d;
  switch(state) {
  case GL4DH_INIT:
    _t0 = -1.0f;
    if(_pId == 0)
      _pId = gl4duCreateProgram("<vs>shaders/credits.vs", "<fs>shaders/credits.fs", NULL);
    gl4duGenMatrix(GL_FLOAT, "modelViewMatrix");
    gl4duGenMatrix(GL_FLOAT, "projectionMatrix");
    if(_quad == 0)
      _quad = gl4dgGenQuadf();
    initText();

    /* projection fixe */
    gl4duBindMatrix("projectionMatrix");
    gl4duLoadIdentityf();
    gl4duFrustumf(-1.0f, 1.0f, -0.5625f, 0.5625f, 1.0f, 1000.0f);
    return;

  case GL4DH_FREE:
    if(_texId) { glDeleteTextures(1, &_texId); _texId = 0; }
    return;

  case GL4DH_UPDATE_WITH_AUDIO:
    return;

  default: /* GL4DH_DRAW */
    if(_t0 < 0.0f) _t0 = (float)SDL_GetTicks();
    t = ((float)SDL_GetTicks() - _t0) / 1000.0f;
    /* d : défilement vers le haut, commence légèrement en dessous */
    d = -1.8f + 0.28f * t;

    glDisable(GL_DEPTH_TEST);
    glClearColor(0.0f, 0.0f, 0.05f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glUseProgram(_pId);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, _texId);
    glUniform1i(glGetUniformLocation(_pId, "tex"), 0);
    glUniform1i(glGetUniformLocation(_pId, "inv"), 1);

    gl4duBindMatrix("modelViewMatrix");
    gl4duLoadIdentityf();
    gl4duTranslatef(0.0f, d, -2.0f);
    gl4duScalef(1.0f, 3.5f, 1.0f);
    gl4duSendMatrices();

    gl4dgDraw(_quad);

    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
    return;
  }
}
