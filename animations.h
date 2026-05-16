/*!\file animations.h
 *
 * \brief Votre espace de liberté : c'est ici que vous pouvez ajouter
 * vos fonctions de transition et d'animation avant de les faire
 * référencées dans le tableau _animations du fichier \ref window.c
 *
 * Des squelettes d'animations et de transitions sont fournis pour
 * comprendre le fonctionnement de la bibliothèque. En bonus des
 * exemples dont un fondu en GLSL.
 *
 * \author Farès BELHADJ, amsi@up8.edu
 * \date April 12, 2023
 */
#ifndef _ANIMATIONS_H

#define _ANIMATIONS_H

#include <GL4D/gl4dh.h>

#ifdef __cplusplus
extern "C" {
#endif

  extern void fondu(void (* a0)(int), void (* a1)(int), Uint32 t, Uint32 et, int state);
  extern void fondunoise(void (* a0)(int), void (* a1)(int), Uint32 t, Uint32 et, int state);
  
  extern void ouverture(int state);
  extern void scene1(int state);
  extern void scene2(int state);
  extern void scene3(int state);
  extern void scene4(int state);
  extern void credits(int state);
  extern void animationsInit(void);

#ifdef __cplusplus
}
#endif

#endif
