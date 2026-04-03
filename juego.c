

#include "ascension_magios.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

const char MENSAJE_GANADOR[] =
    "\n"
    "\x1b[92m" // Esto es el código ansi para el texto en color verde brillante.
    "----------------------------------------------------------------------\n"
    "                  FELICIDADES, AHORA SERÁS ASCENDIDO                  \n"
    "----------------------------------------------------------------------"
    "\x1b[0m\n"; // Esto es el código ansi para resetear a los estilos por default.
const char MENSAJE_PERDEDOR[] =
    "\n"
    "\x1b[91m" // Esto es el código ansi para el texto en color rojo brillante.
    "----------------------------------------------------------------------\n"
    "          LAMENTABLEMENTE, TENDRÁS QUE INTENTARLO NUEVAMENTE          \n"
    "----------------------------------------------------------------------"
    "\x1b[0m\n"; // Esto es el código ansi para resetear a los estilos por default.

const char MENSAJE_INPUT[] = "\n\nIngresa tu movimiento <W|A|S|D|H|L>: ";

int main() {
  srand((unsigned)time(NULL));

  juego_t main;
  inicializar_juego(&main);

  while (estado_juego(main) == 0) {
    mostrar_juego(main);
    printf(MENSAJE_INPUT);
    char movimiento = ' ';
    scanf(" %c", &movimiento);
    realizar_jugada(&main, movimiento);
  }

  if (estado_juego(main) == 1)
    printf(MENSAJE_GANADOR);
  else
    printf(MENSAJE_PERDEDOR);

  return 0;
}
