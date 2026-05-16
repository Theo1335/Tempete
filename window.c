/*!\file window.c
 *
 * \brief Utilisation de GL4Dummies pour réaliser une démo.
 *
 * Ici est géré l'ouverture de la fenêtre ainsi que l'ordonnancement
 * des animations. Apriori les seuls éléments à modifier ici lors de
 * votre intégration sont le tableau static \ref _animations et le nom
 * du fichier audio à lire.
 *
 * \author Farès BELHADJ, amsi@up8.edu
 * \date April 12, 2023
 */
#include <stdlib.h>
#include <SDL2/SDL.h>
#include <GL4D/gl4du.h>
#include <GL4D/gl4dh.h>
#include <GL4D/gl4duw_SDL2.h>
#include "animations.h"
#include "audioHelper.h"

/* Prototypes des fonctions statiques contenues dans ce fichier C. */
static void init(void);
static void quit(void);
static void resize(int w, int h);
static void keydown(int keycode);

/* Dans unzip/miniunz.c */
extern int muExtrFile1();
extern int muExtrFile2();

/*!\brief tableau contenant les animations sous la forme de timeline,
 * ce tableau se termine toujours par l'élémént {0, NULL, NULL,
 * NULL} */
static GL4DHanime _animations[] = {
  { 5000, ouverture, NULL, NULL         },
  { 4000, ouverture, scene1, fondu      },
  { 15000, scene1,  NULL,    NULL       }, /* mer calme, caméra orbite  */
  {  4000, scene1,  scene2,  fondu      }, /* transition                */
  { 12000, scene2,  NULL,    NULL       }, /* premiers signes           */
  {  4000, scene2,  scene3,  fondunoise }, /* transition bruitée        */
  { 20000, scene3,  NULL,    NULL       }, /* tempête                   */
  {  4000, scene3,  scene4,  fondu      }, /* transition                */
  { 18000, scene4,  NULL,    NULL       }, /* calme après la tempête    */
  {  5000, scene4,  credits, fondu      }, /* transition                */
  { 28000, credits, NULL,    NULL       }, /* crédits                   */
  {     0, NULL,    NULL,    NULL       }  /* fin                       */
};

/*!\brief dimensions initiales de la fenêtre */
static GLfloat _dim[] = {1920, 1080};

/*!\brief fonction principale : initialise la fenêtre, OpenGL, audio
 * et lance la boucle principale (infinie).
 */
int main(int argc, char ** argv) {
  SDL_SetHint(SDL_HINT_VIDEO_MAC_FULLSCREEN_SPACES, "0");
  muExtrFile1();
  muExtrFile2();
  if(!gl4duwCreateWindow(argc, argv, "Ateliers API8 - démo",
			 GL4DW_POS_UNDEFINED, GL4DW_POS_UNDEFINED,
			 _dim[0], _dim[1],
			 GL4DW_SHOWN | GL4DW_FULLSCREEN_DESKTOP))
    return 1;
  init();
  atexit(quit);
  gl4duwResizeFunc(resize);
  gl4duwKeyDownFunc(keydown);
  gl4duwDisplayFunc(gl4dhDraw);

  ahInitAudio("assets/bwv849a.mid");

  gl4duwMainLoop();
  return 0;
}

/*!\brief Cette fonction initialise les paramètres et éléments OpenGL
 * ainsi que les divers données et fonctionnalités liées à la gestion
 * des animations.
 */
static void init(void) {
  glClearColor(0.2f, 0.2f, 0.2f, 0.0f);
  gl4dhInit(_animations, _dim[0], _dim[1], animationsInit);
  glViewport(0, 0, _dim[0], _dim[1]);
}

/*!\brief paramétre la vue (viewPort) OpenGL en fonction des
 * dimensions de la fenêtre.
 * \param w largeur de la fenêtre.
 * \param w hauteur de la fenêtre.
 */
static void resize(int w, int h) {
  _dim[0] = w; _dim[1] = h;
  glViewport(0, 0, _dim[0], _dim[1]);
  fprintf(stderr,
          "******** ATTENTION ! UN RESIZE A ÉTÉ DÉCLENCHÉ,"
	  "NOUS EFFECTUONS UN RAPPEL AUX ÉTATS INIT \n"
	  "******** => POTENTIELS FUITES MÉMOIRES SI DES TESTS "
	  "NE SONT PAS EFFECTUÉS CORRECTEMENT.\n" );
  gl4dhInit(_animations, _dim[0], _dim[1], animationsInit);
}

/*!\brief permet de gérer les évènements clavier-down.
 * \param keycode code de la touche pressée.
 */
static void keydown(int keycode) {
  switch(keycode) {
  case SDLK_ESCAPE:
  case 'q':
    exit(0);
  default: break;
  }
}

/*!\brief appelée à la sortie du programme (atexit).
 */
static void quit(void) {
  ahClean();
  gl4duClean(GL4DU_ALL);
}
