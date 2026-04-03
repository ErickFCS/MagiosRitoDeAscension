
#include "ascension_magios.h"
#include "utiles.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define ANSI_NEGRO "\x1b[90m"
#define ANSI_ROJO "\x1b[91m"
#define ANSI_VERDE "\x1b[92m"
#define ANSI_AMARILLO "\x1b[93m"
#define ANSI_AZUL "\x1b[94m"
#define ANSI_MAGENTA "\x1b[95m"
#define ANSI_CYAN "\x1b[96m"
#define ANSI_BLANCO "\x1b[97m"
#define ANSI_RESET "\x1b[0m"

#define MAX_CASILLAS (MAX_FILAS * MAX_COLUMNAS)

const char MOVIMIENTO_ABAJO = 'S';
const char MOVIMIENTO_ARRIBA = 'W';
const char MOVIMIENTO_DERECHA = 'D';
const char MOVIMIENTO_IZQUIERDA = 'A';

const char MOVIMIENTO_ANTORCHAS = 'L';
const char MOVIMIENTO_HECHIZO = 'H';

const char SIMBOLO_MAPA_VACIO = 'V';
const char SIMBOLO_MAPA_HOMERO = 'H';
const char SIMBOLO_MAPA_PERGAMINO = 'P';
const char SIMBOLO_MAPA_ALTAR = 'A';
const char SIMBOLO_MAPA_RUNA = 'U';
const char SIMBOLO_MAPA_PAREDES = 'X';
const char SIMBOLO_MAPA_CAMINO = 'C';
const char SIMBOLO_MAPA_CATAPULTA = 'F';
const char SIMBOLO_MAPA_PIEDRA_DEL_CASTIGO = 'R';
const char SIMBOLO_MAPA_TOTEM = 'T';

const char PRINTF_OUTPUT_TEMPLATE[] = " %c";

const bool USAR_ESTILOS = true;
const char ESTILO_VACIO[] = ANSI_ROJO "██" ANSI_RESET;
const char ESTILO_HOMERO[] = "👨‍";
const char ESTILO_PERGAMINO[] = "📜";
const char ESTILO_ALTAR[] = "█⛩️";
const char ESTILO_RUNA[] = "🔣";
const char ESTILO_PAREDES[] = ANSI_NEGRO "██" ANSI_RESET;
const char ESTILO_CAMINO[] = ANSI_BLANCO "██" ANSI_RESET;
const char ESTILO_CATAPULTA[] = "🏹";
const char ESTILO_PIEDRA_DEL_CASTIGO[] = "🪨";
const char ESTILO_TOTEM[] = "🗿";

const bool USAR_STATUS_BAR = true;
const char *STATUS_BAR =
    "Nivel: %d/%d Hechizos:             %d/%d\n"
    "Vidas: %d/%d Antorchas(Por Nivel): %d/%d\n"
    "Pergamino Recolectado: %s\n"
    "Objetivo: %s\n\n";
const char *MENSAJE_PERGAMINO_RECOLECTADO[] = {"no", "si"};
const char *MENSAJE_OBJETIVO_RECOLECTAR_PERGAMINO = "Ve al pergamino";
const char *MENSAJE_OBJETIVO_IR_AL_ALTAR = "Ve al altar";

const bool MOSTRAR_AYUDA = true;
const char MENSAJE_AYUDA[] =
    "\n" ANSI_AZUL
    "----------------------------------------------------------------------\n" ANSI_BLANCO
    "              ¡COMPLETA TODOS LOS NIVELES PARA ASCENDER!              \n" ANSI_AZUL
    "----------------------------------------------------------------------\n" ANSI_BLANCO
    "                              CONTROLES:                              \n"
    "             ARRIBA (%c)                      USAR ANTORCHA (%c)        \n"
    "IZQUIERDA (%c)          DERECHA (%c)                                    \n"
    "             ABAJO  (%c)                      USAR HECHIZO  (%c)        \n" ANSI_AZUL
    "----------------------------------------------------------------------\n" ANSI_BLANCO
    "                               DETALLES                               \n"
    "                                                                      \n"
    " LA ANTORCHA ILUMINA EL CAMINO A UNA DISTANCIA MANHATTAN DE HASTA %d  \n"
    "                                                                      \n"
    "               EL HECHIZO REVELADOR ILUMINA TODO EL CAMINO            \n"
    "                                                                      \n" ANSI_AZUL
    "----------------------------------------------------------------------\n" ANSI_RESET;

const int NIVEL_INICIAL = 1;

const bool ESTADO_BASE_CAMINO_VISIBLE = false;
const bool ESTADO_BASE_ANTORCHA_ENCENDIDA = false;

const bool RECOLECTO_PERGAMINO_AL_INICIO_DEL_NIVEL = false;

const int CANTIDAD_VIDAS_INICIAL = 5;
const int CANTIDAD_HECHIZOS_INICIAL = 5;

const int CANTIDAD_ANTORCHAS_POR_NIVEL = 5;
const int DISTANCIA_ILUMINACION_ANTORCHA = 3; // En distancia manhattan.

const int CANTIDAD_TOTEMS_EN_MAPA_POR_NIVEL = 5;
const int CANTIDAD_PIEDRAS_EN_MAPA_POR_NIVEL = 10;
const int CANTIDAD_CATAPULTAS_EN_MAPA_POR_NIVEL = 1;

const int INDICE_CAMINO_DE_PARTIDA_PERSONAJE = 0;

/*
 * Pre condiciones: -
 * Post condiciones: Retorna la distancia de [valor] al cero.
 */
int valor_absoluto(int valor) {
  if (valor < 0)
    return valor * -1;

  return valor;
}

/*
 * Pre condiciones: -
 * Post condiciones: Retorna la distancia manhattan entre [punto_a] y [punto_b].
 */
int distancia_manhattan(coordenada_t punto_a, coordenada_t punto_b) {
  int distancia_entre_filas = valor_absoluto(punto_a.fil - punto_b.fil);
  int distancia_entre_columnas = valor_absoluto(punto_a.col - punto_b.col);

  return distancia_entre_filas + distancia_entre_columnas;
}

/*
 * Pre condiciones: [Valor_maximo] tiene que ser mayor que [valor_minimo].
 * srand tiene que haber sido llamada.
 * Post condiciones: Retorna un numero pseudo-aleatorio mayor o igual
 * a [valor_minimo] y menor que [valor_maximo].
 */
int rand_int(int valor_minimo, int valor_maximo) {
  return rand() % (valor_maximo - valor_minimo) + valor_minimo;
}

/*
 * Pre condiciones: [Fila_maxima] tiene que ser mayor a [fila_minima].
 * Y [columna_maxima] tiene que ser mayor a [columna_minima].
 * Post condiciones: Retorna una coordenada pseudo-aleatoria con
 * valores de fila y columna mayores o iguales a sus mínimos y
 * menores a sus maximos.
 */
coordenada_t rand_coordenada(int fila_minima, int fila_maxima, int columna_minima, int columna_maxima) {
  int fila = rand_int(fila_minima, fila_maxima);
  int columna = rand_int(columna_minima, columna_maxima);
  coordenada_t resultado;
  resultado.fil = fila;
  resultado.col = columna;

  return resultado;
}

/*
 * Pre condiciones: -
 * Post condiciones: Retorna true si el valor de fila y columna
 * son iguales para las dos coordenadas.
 */
bool coordenadas_iguales(coordenada_t coordenada_a, coordenada_t coordenada_b) {
  return (coordenada_a.col == coordenada_b.col) && (coordenada_a.fil == coordenada_b.fil);
}

/*
 * Pre condiciones: -
 * Post condiciones: Retorna el índice de la primera coordenada en [coordenadas]
 * igual a [coordenada]. Si no hay, retorna -1.
 */
int buscar_coordenada_en_coordenadas(const coordenada_t coordenadas[MAX_CASILLAS], int tope_coordenadas, coordenada_t coordenada) {
  bool se_encontro = false;
  int indice = 0;
  while (!se_encontro && indice < tope_coordenadas) {
    if (coordenadas_iguales(coordenadas[indice], coordenada)) {
      se_encontro = true;
    } else {
      indice++;
    }
  }

  if (!se_encontro)
    indice = -1;

  return indice;
}

/*
 * Pre condiciones: -
 * Post condiciones: Retorna el índice del primer elemento en [elementos]
 * igual a [elemento]. Si no hay, retorna -1.
 */
int buscar_elemento_en_elementos(const objeto_t elementos[MAX_ELEMENTOS], int tope_elementos, objeto_t elemento) {
  bool se_encontro = false;
  int indice = 0;
  while (!se_encontro && indice < tope_elementos) {
    if (coordenadas_iguales(elementos[indice].posicion, elemento.posicion) && elementos[indice].tipo == elemento.tipo) {
      se_encontro = true;
    } else {
      indice++;
    }
  }

  if (!se_encontro)
    indice = -1;

  return indice;
}

/*
 * Pre condiciones: -
 * Post condiciones: Retorna el índice del primer elemento en [elementos] con
 * coordenada igual a [coordenada]. Si no hay, retorna -1.
 */
int buscar_coordenada_en_elementos(const objeto_t elementos[MAX_ELEMENTOS], int tope_elementos, coordenada_t coordenada) {
  bool se_encontro = false;
  int indice = 0;
  while (!se_encontro && indice < tope_elementos) {
    if (coordenadas_iguales(elementos[indice].posicion, coordenada)) {
      se_encontro = true;
    } else {
      indice++;
    }
  }

  if (!se_encontro)
    indice = -1;

  return indice;
}

/*
 * Pre condiciones: -
 * Post condiciones: Elimina el primer elemento, si hay, en [elementos] iguales a [elemento].
 * Y devuelve su indice, si no elimnó nada, retorna -1. Desordena [elementos].
 */
int remover_elemento_por_elemento(objeto_t elementos[MAX_ELEMENTOS], int *tope_elementos, objeto_t elemento) {
  int indice_del_elemento_a_eliminar = buscar_elemento_en_elementos(elementos, *tope_elementos, elemento);

  if (indice_del_elemento_a_eliminar != -1) {
    (*tope_elementos)--;
    elementos[indice_del_elemento_a_eliminar] = elementos[*tope_elementos];
  }

  return indice_del_elemento_a_eliminar;
}

/*
 * Pre condiciones: -
 * Post condiciones: Elimina todos los elementos en [elementos] con coordenada igual a [coordenada].
 * Desordena [elementos].
 */
void remover_elementos_por_coordenada(objeto_t elementos[MAX_ELEMENTOS], int *tope_elementos, coordenada_t coordenada) {
  int indice_del_elemento_a_eliminar = buscar_coordenada_en_elementos(elementos, *tope_elementos, coordenada);

  while (indice_del_elemento_a_eliminar != -1) {
    (*tope_elementos)--;
    elementos[indice_del_elemento_a_eliminar] = elementos[*tope_elementos];

    indice_del_elemento_a_eliminar = buscar_coordenada_en_elementos(elementos, *tope_elementos, coordenada);
  }
}

/*
 * Pre condiciones: -
 * Post condiciones: Reinicia [personaje] con los valores para un nuevo nivel.
 */
void reiniciar_personaje(personaje_t *personaje, coordenada_t coordenada_inicial) {
  personaje->posicion = coordenada_inicial;
  personaje->antorchas = CANTIDAD_ANTORCHAS_POR_NIVEL;
  personaje->antorcha_encendida = ESTADO_BASE_ANTORCHA_ENCENDIDA;
  personaje->recolecto_pergamino = RECOLECTO_PERGAMINO_AL_INICIO_DEL_NIVEL;
}

/*
 * Pre condiciones: -
 * Post condiciones: Inicializa el [personaje], cargando todos los valores para
 * el inicio de juego.
 */
void inicializar_personaje(personaje_t *personaje, coordenada_t coordenada_inicial) {
  personaje->vidas_restantes = CANTIDAD_VIDAS_INICIAL;
  personaje->hechizos_reveladores = CANTIDAD_HECHIZOS_INICIAL;
  reiniciar_personaje(personaje, coordenada_inicial);
}

/*
 * Pre condiciones: -
 * Post condiciones: Posiciona [valor] en [coordenada] de [vector] si [coordenada]
 * está dentro de [vector].
 */
void posicionar_en(char vector[MAX_FILAS][MAX_COLUMNAS], coordenada_t coordenada, char valor) {
  if (coordenada.col >= 0 && coordenada.fil >= 0 &&
      coordenada.col < MAX_COLUMNAS &&
      coordenada.fil < MAX_FILAS)
    vector[coordenada.fil][coordenada.col] = valor;
}

/*
 * Pre condiciones: [Nivel] tiene que haber sido inicializado con `inicializar_nivel`.
 * Post condiciones: Busca en los vectores del nivel y retorna el símbolo
 * correspondiente al elemento que se encuentra en [coordenada].
 * Si no hay nada, retorna SIMBOLO_MAPA_VACIO.
 */
char obtener_elemento_en_coordenada(const nivel_t *nivel, coordenada_t coordenada) {
  if (nivel->tope_camino > INDICE_CAMINO_DE_PARTIDA_PERSONAJE &&
      coordenadas_iguales(nivel->camino[INDICE_CAMINO_DE_PARTIDA_PERSONAJE], coordenada)) {
    return SIMBOLO_MAPA_RUNA;
  }

  if (nivel->tope_camino > INDICE_CAMINO_DE_PARTIDA_PERSONAJE + 1 &&
      coordenadas_iguales(nivel->camino[nivel->tope_camino - 1], coordenada)) {
    return SIMBOLO_MAPA_ALTAR;
  }

  int indice_obstaculos = buscar_coordenada_en_elementos(nivel->obstaculos, nivel->tope_obstaculos, coordenada);
  if (indice_obstaculos != -1)
    return nivel->obstaculos[indice_obstaculos].tipo;

  int indice_herramientas = buscar_coordenada_en_elementos(nivel->herramientas, nivel->tope_herramientas, coordenada);
  if (indice_herramientas != -1)
    return nivel->herramientas[indice_herramientas].tipo;

  if (coordenadas_iguales(nivel->pergamino, coordenada))
    return SIMBOLO_MAPA_PERGAMINO;

  if (buscar_coordenada_en_coordenadas(nivel->paredes, nivel->tope_paredes, coordenada) != -1)
    return SIMBOLO_MAPA_PAREDES;

  if (buscar_coordenada_en_coordenadas(nivel->camino, nivel->tope_camino, coordenada) != -1)
    return SIMBOLO_MAPA_CAMINO;

  return SIMBOLO_MAPA_VACIO;
}

/*
 * Pre condiciones: [Nivel] tiene que haber sido inicializado con `inicializar_nivel`.
 * Post condiciones: Carga [terreno] con todos los elementos del nivel.
 * No incluye al personaje.
 */
void obtener_terreno(const nivel_t *nivel, char terreno[MAX_FILAS][MAX_COLUMNAS]) {
  for (int fila = 0; fila < MAX_FILAS; fila++)
    for (int columna = 0; columna < MAX_COLUMNAS; columna++)
      terreno[fila][columna] = SIMBOLO_MAPA_VACIO;

  for (int indice = 0; indice < nivel->tope_camino; indice++)
    posicionar_en(terreno, nivel->camino[indice], SIMBOLO_MAPA_CAMINO);

  for (int indice = 0; indice < nivel->tope_herramientas; indice++)
    posicionar_en(terreno, nivel->herramientas[indice].posicion, nivel->herramientas[indice].tipo);
  for (int indice = 0; indice < nivel->tope_obstaculos; indice++)
    posicionar_en(terreno, nivel->obstaculos[indice].posicion, nivel->obstaculos[indice].tipo);

  posicionar_en(terreno, nivel->pergamino, SIMBOLO_MAPA_PERGAMINO);

  if (nivel->tope_camino > INDICE_CAMINO_DE_PARTIDA_PERSONAJE)
    posicionar_en(terreno, nivel->camino[INDICE_CAMINO_DE_PARTIDA_PERSONAJE], SIMBOLO_MAPA_RUNA);
  if (nivel->tope_camino > INDICE_CAMINO_DE_PARTIDA_PERSONAJE + 1)
    posicionar_en(terreno, nivel->camino[nivel->tope_camino - 1], SIMBOLO_MAPA_ALTAR);

  for (int indice = 0; indice < nivel->tope_paredes; indice++)
    posicionar_en(terreno, nivel->paredes[indice], SIMBOLO_MAPA_PAREDES);
}

/*
 * Pre condiciones: [Nivel] tiene que haber sido inicializado con `inicializar_nivel`.
 * Post condiciones: [Elementos] tendra [cantidad_deseada] de nuevos elementos de símbolo [tipo],
 * Esto, si y solo si en [elementos] entran [cantidad_deseada] de nuevos elementos y hay
 * coordenadas válidas. En caso contrario, habrán todos los que puedieron
 * entrar. Una coordenada válida es entendida como toda coordenada con símbolo diferente a:
 * Pared, Runa, Altar, Catapulta, Totem, Piedra, y Pergamino.
 */
void obtener_elementos(objeto_t elementos[MAX_ELEMENTOS], int *tope_elementos, nivel_t *nivel, char tipo, int cantidad_deseada) {
  int cantidad_actual = 0;

  while (cantidad_actual < cantidad_deseada && *tope_elementos < MAX_ELEMENTOS) {
    coordenada_t coordenada_tentativa = rand_coordenada(0, MAX_FILAS, 0, MAX_COLUMNAS);
    char elemento_en_coordenada_tentativa = obtener_elemento_en_coordenada(nivel, coordenada_tentativa);

    if (elemento_en_coordenada_tentativa == SIMBOLO_MAPA_VACIO ||
        elemento_en_coordenada_tentativa == SIMBOLO_MAPA_CAMINO) {
      elementos[*tope_elementos].tipo = tipo;
      elementos[*tope_elementos].posicion = coordenada_tentativa;
      (*tope_elementos)++;

      cantidad_actual++;
    }
  }
}

/*
 * Pre condiciones: [Nivel] tiene que haber sido inicializado con `inicializar_nivel`.
 * Post condiciones: Pergamino tendra una nueva coordenada en el camino si
 * y solo si, existe una coordenada de camino vacia. Si no, mantiene su
 * coordenada previa.
 */
void obtener_pergamino(nivel_t *nivel) {
  if (nivel->tope_camino <= 2)
    return;

  bool se_pudo = false;
  while (!se_pudo) {
    coordenada_t coordenada_tentativa = nivel->camino[rand_int(1, nivel->tope_camino - 1)];
    char elemento_en_coordenada_tentativa = obtener_elemento_en_coordenada(nivel, coordenada_tentativa);

    if (elemento_en_coordenada_tentativa == SIMBOLO_MAPA_CAMINO) {
      nivel->pergamino = coordenada_tentativa;
      se_pudo = true;
    }
  }
}

/*
 * Pre condiciones: [Nivel] tiene que haber sido inicializado con `inicializar_nivel`.
 * Post condiciones: [Elementos] tendrá [cantidad_deseada] de nuevos elementos con símbolo [tipo],
 * Esto, si y solo si en [elementos] entran [cantidad_deseada] de nuevos elementos
 * y hay coordenadas válidas. En caso contrario, habrán todos los que puedieron entrar.
 * Una coordenada válida es entendido como toda coordenada diferente a:
 * Camino, Pared, Runa, Altar, Catapulta, Totem, Piedra, y Pergamino.
 */
void obtener_elemento_fuera_del_camino(objeto_t elementos[MAX_ELEMENTOS], int *tope_elementos, nivel_t *nivel, char tipo, int cantidad_deseada) {
  int cantidad_actual = 0;

  while (cantidad_actual < cantidad_deseada && *tope_elementos < MAX_ELEMENTOS) {
    coordenada_t coordenada_tentativa = rand_coordenada(0, MAX_FILAS, 0, MAX_COLUMNAS);
    char elemento_en_coordenada_tentativa = obtener_elemento_en_coordenada(nivel, coordenada_tentativa);

    if (elemento_en_coordenada_tentativa == SIMBOLO_MAPA_VACIO) {
      elementos[*tope_elementos].tipo = tipo;
      elementos[*tope_elementos].posicion = coordenada_tentativa;
      (*tope_elementos)++;

      cantidad_actual++;
    }
  }
}

/*
 * Pre condiciones: -
 * Post condiciones: Inicializa nivel con todos sus campos.
 */
void inicializar_nivel(nivel_t *nivel, int numero_de_nivel) {
  obtener_mapa(nivel->paredes, &(nivel->tope_paredes), nivel->camino, &(nivel->tope_camino), numero_de_nivel);
  nivel->tope_herramientas = 0;
  nivel->tope_obstaculos = 0;
  nivel->pergamino.fil = -1;
  nivel->pergamino.col = -1;

  obtener_pergamino(nivel);

  obtener_elementos(nivel->herramientas, &(nivel->tope_herramientas), nivel, SIMBOLO_MAPA_TOTEM, CANTIDAD_TOTEMS_EN_MAPA_POR_NIVEL);
  obtener_elementos(nivel->obstaculos, &(nivel->tope_obstaculos), nivel, SIMBOLO_MAPA_PIEDRA_DEL_CASTIGO, CANTIDAD_PIEDRAS_EN_MAPA_POR_NIVEL);
  obtener_elemento_fuera_del_camino(nivel->obstaculos, &(nivel->tope_obstaculos), nivel, SIMBOLO_MAPA_CATAPULTA, CANTIDAD_CATAPULTAS_EN_MAPA_POR_NIVEL);
}

/*
 * Pre condiciones: -
 * Post condiciones: Inicializa el juego, cargando toda la información inicial de Homero y de los 3 niveles.
 */
void inicializar_juego(juego_t *juego) {
  juego->tope_niveles = MAX_NIVELES;
  for (int indice = 0; indice < juego->tope_niveles; indice++)
    inicializar_nivel(&((juego->niveles)[indice]), indice + 1); // +1 pues el numero_de_nivel no es su indice.

  juego->nivel_actual = NIVEL_INICIAL;

  juego->camino_visible = true; // Dado a que no llamamos a actualizar nivel ni bien inicia el juego, hago que el camino sea visible, pues el personaje comienza sobre la runa.

  int indice_nivel_actual = juego->nivel_actual - 1;
  inicializar_personaje(&(juego->homero), juego->niveles[indice_nivel_actual].camino[INDICE_CAMINO_DE_PARTIDA_PERSONAJE]);
}

/*
 * Pre condiciones: El juego debe estar inicializado previamente con `inicializar_juego` y el nivel actual del juego tiene que ser 1 o 2.
 * Post condiciones: Actualizará el nivel actual el juego y el personaje para comenzar el siguiente nivel.
 */
void cambiar_nivel(juego_t *juego) {
  if (juego->nivel_actual >= MAX_NIVELES || juego->nivel_actual < NIVEL_INICIAL)
    return;

  juego->camino_visible = true;

  (juego->nivel_actual)++;
  int indice_nivel_actual = juego->nivel_actual - 1;
  reiniciar_personaje(&(juego->homero), juego->niveles[indice_nivel_actual].camino[INDICE_CAMINO_DE_PARTIDA_PERSONAJE]);
}

/*
 * Pre condiciones: -
 * Post condiciones: Elimina todos los caminos de [caminos] con coordenada [coordenada_camino].
 * Manteniendo el orden original del [caminos].
 */
void eliminar_camino(coordenada_t caminos[], int *tope_caminos, coordenada_t coordenada_camino) {
  int indice_a_eliminar = buscar_coordenada_en_coordenadas(caminos, *tope_caminos, coordenada_camino);

  while (indice_a_eliminar != -1) {
    for (int indice = indice_a_eliminar + 1; indice < *tope_caminos; indice++) {
      caminos[indice - 1] = caminos[indice];
    }
    (*tope_caminos)--;

    indice_a_eliminar = buscar_coordenada_en_coordenadas(caminos, *tope_caminos, coordenada_camino);
  }
}

/*
 * Pre condiciones: [Juego] debe estar inicializado previamente con `inicializar_juego`.
 * Post condiciones: Una coordenada en la que no este:
 * Homero, Una Pared, La Runa, O el Altar. Es elegida al azar. Si resulta tener un camino.
 * Todos los caminos con esa coordenada son eliminados de su vector. Preservando el orden.
 */
void disparar_catapulta(juego_t *juego) {
  int indice_nivel_actual = juego->nivel_actual - 1;
  nivel_t *nivel_actual = &(juego->niveles[indice_nivel_actual]);

  bool se_pudo = false;

  while (!se_pudo) {
    coordenada_t coordenada_tentativa = rand_coordenada(0, MAX_FILAS, 0, MAX_COLUMNAS);

    bool esta_homero = coordenadas_iguales(coordenada_tentativa, juego->homero.posicion);
    bool hay_pared = buscar_coordenada_en_coordenadas(nivel_actual->paredes, nivel_actual->tope_paredes, coordenada_tentativa) != -1;
    bool esta_runa = false;
    bool esta_altar = false;
    if (nivel_actual->tope_camino > 0) {
      esta_runa = coordenadas_iguales(coordenada_tentativa, nivel_actual->camino[0]);
      esta_altar = coordenadas_iguales(coordenada_tentativa, nivel_actual->camino[nivel_actual->tope_camino - 1]);
    }

    if (!esta_homero && !hay_pared && !esta_runa && !esta_altar) {
      bool hay_camino = buscar_coordenada_en_coordenadas(nivel_actual->camino, nivel_actual->tope_camino, coordenada_tentativa) != -1;

      if (hay_camino) {
        eliminar_camino(nivel_actual->camino, &(nivel_actual->tope_camino), coordenada_tentativa);
        se_pudo = true;

      } else {
        se_pudo = true;
      }
    }
  }
}

/*
 * Pre condiciones: [Juego] debe estar inicializado previamente con `inicializar_juego`
 * Post condiciones: Actualiza todos los valores del juego en función de la coordenada
 * actual del personaje. Reestable los valores post-moviemiento de coordenada.
 */
void actualizar_juego(juego_t *juego) {
  juego->homero.antorcha_encendida = ESTADO_BASE_ANTORCHA_ENCENDIDA;
  juego->camino_visible = ESTADO_BASE_CAMINO_VISIBLE;

  int indice_nivel_actual = juego->nivel_actual - 1;
  nivel_t *nivel_actual = &(juego->niveles[indice_nivel_actual]);

  coordenada_t coordenada_personaje = juego->homero.posicion;
  char elemento_bajo_personaje = obtener_elemento_en_coordenada(nivel_actual, coordenada_personaje);

  if (buscar_coordenada_en_coordenadas(nivel_actual->camino, nivel_actual->tope_camino, coordenada_personaje) == -1)
    juego->homero.vidas_restantes--;

  objeto_t posible_totem;
  posible_totem.posicion = coordenada_personaje;
  posible_totem.tipo = SIMBOLO_MAPA_TOTEM;
  int indice_totem = remover_elemento_por_elemento(nivel_actual->herramientas, &(nivel_actual->tope_herramientas), posible_totem);
  while (indice_totem != -1) {
    juego->homero.vidas_restantes++;

    indice_totem = remover_elemento_por_elemento(nivel_actual->herramientas, &(nivel_actual->tope_herramientas), posible_totem);
  }

  if (elemento_bajo_personaje == SIMBOLO_MAPA_RUNA) {
    juego->camino_visible = true;
    disparar_catapulta(juego);

  } else if (elemento_bajo_personaje == SIMBOLO_MAPA_ALTAR) {
    if (estado_nivel(*nivel_actual, juego->homero))
      cambiar_nivel(juego);

  } else if (elemento_bajo_personaje == SIMBOLO_MAPA_PERGAMINO) {
    if (!(juego->homero.recolecto_pergamino))
      juego->camino_visible = true;
    juego->homero.recolecto_pergamino = true;

  } else if (elemento_bajo_personaje == SIMBOLO_MAPA_PIEDRA_DEL_CASTIGO) {
    juego->homero.recolecto_pergamino = false;
    obtener_pergamino(nivel_actual);
    remover_elementos_por_coordenada(juego->niveles[indice_nivel_actual].obstaculos, &(juego->niveles[indice_nivel_actual].tope_obstaculos), coordenada_personaje);
  }
}

/*
 * Pre condiciones: [Juego] debe estar inicializado previamente con `inicializar_juego`
 * Post condiciones: Evalúa si el movimiento es válido, y de ser así lo realiza,
 * y llama a `actualizar_juego`. Incluye como movimiento el uso de antorchas y Hechizos.
 */
void realizar_jugada(juego_t *juego, char movimiento) {
  int indice_nivel_actual = juego->nivel_actual - 1;
  nivel_t *nivel_actual = &(juego->niveles[indice_nivel_actual]);

  personaje_t *personaje = &(juego->homero);
  coordenada_t nueva_coordenada = personaje->posicion;

  if (movimiento == MOVIMIENTO_ABAJO) {
    if ((personaje->posicion.fil + 1) < MAX_FILAS)
      nueva_coordenada.fil++;

  } else if (movimiento == MOVIMIENTO_ARRIBA) {
    if ((personaje->posicion.fil - 1) >= 0)
      nueva_coordenada.fil--;

  } else if (movimiento == MOVIMIENTO_DERECHA) {
    if ((personaje->posicion.col + 1) < MAX_COLUMNAS)
      nueva_coordenada.col++;

  } else if (movimiento == MOVIMIENTO_IZQUIERDA) {
    if ((personaje->posicion.col - 1) >= 0)
      nueva_coordenada.col--;

  } else if (movimiento == MOVIMIENTO_ANTORCHAS) {
    int indice_camino = buscar_coordenada_en_coordenadas(nivel_actual->camino, nivel_actual->tope_camino, personaje->posicion);
    if (personaje->antorchas > 0 && !personaje->antorcha_encendida &&
        !juego->camino_visible && indice_camino != INDICE_CAMINO_DE_PARTIDA_PERSONAJE) {
      personaje->antorchas--;
      personaje->antorcha_encendida = true;
    }

  } else if (movimiento == MOVIMIENTO_HECHIZO) {
    int indice_camino = buscar_coordenada_en_coordenadas(nivel_actual->camino, nivel_actual->tope_camino, personaje->posicion);
    if (personaje->hechizos_reveladores > 0 && !juego->camino_visible &&
        indice_camino != INDICE_CAMINO_DE_PARTIDA_PERSONAJE) {
      personaje->hechizos_reveladores--;
      juego->camino_visible = true;
      disparar_catapulta(juego);
    }
  }

  if (!coordenadas_iguales(personaje->posicion, nueva_coordenada) &&
      buscar_coordenada_en_coordenadas(nivel_actual->paredes, nivel_actual->tope_paredes, nueva_coordenada) == -1) {
    personaje->posicion = nueva_coordenada;
    actualizar_juego(juego);
  }
}

/*
 * Pre condiciones: El juego debe estar inicializado previamente con `inicializar_juego `.
 * Post condiciones: Imprime el juego por pantalla.
 */
void mostrar_juego(juego_t juego) {
  char terreno[MAX_FILAS][MAX_COLUMNAS];
  int indice_nivel_actual = juego.nivel_actual - 1;
  nivel_t *nivel_actual = &(juego.niveles[indice_nivel_actual]);
  obtener_terreno(nivel_actual, terreno);

  coordenada_t coordenada_personaje = juego.homero.posicion;
  terreno[coordenada_personaje.fil][coordenada_personaje.col] = SIMBOLO_MAPA_HOMERO;

  system("clear");

  if (MOSTRAR_AYUDA) {
    printf(MENSAJE_AYUDA,
           MOVIMIENTO_ARRIBA,
           MOVIMIENTO_ANTORCHAS,
           MOVIMIENTO_IZQUIERDA,
           MOVIMIENTO_DERECHA,
           MOVIMIENTO_ABAJO,
           MOVIMIENTO_HECHIZO,
           DISTANCIA_ILUMINACION_ANTORCHA);
  }

  if (USAR_STATUS_BAR) {
    const char *mensaje_objetivo = MENSAJE_OBJETIVO_RECOLECTAR_PERGAMINO;
    if (juego.homero.recolecto_pergamino)
      mensaje_objetivo = MENSAJE_OBJETIVO_IR_AL_ALTAR;
    printf(STATUS_BAR,
           juego.nivel_actual, MAX_NIVELES,
           juego.homero.hechizos_reveladores, CANTIDAD_HECHIZOS_INICIAL,
           juego.homero.vidas_restantes, CANTIDAD_VIDAS_INICIAL,
           juego.homero.antorchas, CANTIDAD_ANTORCHAS_POR_NIVEL,
           MENSAJE_PERGAMINO_RECOLECTADO[juego.homero.recolecto_pergamino],
           mensaje_objetivo);
  }

  for (int fila = 0; fila < MAX_FILAS; fila++) {
    for (int columna = 0; columna < MAX_COLUMNAS; columna++) {
      if (USAR_ESTILOS) {
        if (terreno[fila][columna] == SIMBOLO_MAPA_VACIO) {
          printf(ESTILO_VACIO);

        } else if (terreno[fila][columna] == SIMBOLO_MAPA_CAMINO) {
          if (juego.camino_visible ||
              (juego.homero.antorcha_encendida &&
               distancia_manhattan(coordenada_personaje, (coordenada_t){fila, columna}) <= DISTANCIA_ILUMINACION_ANTORCHA)) {
            printf(ESTILO_CAMINO);

          } else {
            printf(ESTILO_VACIO);
          }

        } else if (terreno[fila][columna] == SIMBOLO_MAPA_HOMERO) {
          printf(ESTILO_HOMERO);

        } else if (terreno[fila][columna] == SIMBOLO_MAPA_PERGAMINO) {
          printf(ESTILO_PERGAMINO);

        } else if (terreno[fila][columna] == SIMBOLO_MAPA_ALTAR) {
          printf(ESTILO_ALTAR);

        } else if (terreno[fila][columna] == SIMBOLO_MAPA_RUNA) {
          printf(ESTILO_RUNA);

        } else if (terreno[fila][columna] == SIMBOLO_MAPA_PAREDES) {
          printf(ESTILO_PAREDES);

        } else if (terreno[fila][columna] == SIMBOLO_MAPA_CATAPULTA) {
          printf(ESTILO_CATAPULTA);

        } else if (terreno[fila][columna] == SIMBOLO_MAPA_PIEDRA_DEL_CASTIGO) {
          printf(ESTILO_PIEDRA_DEL_CASTIGO);

        } else if (terreno[fila][columna] == SIMBOLO_MAPA_TOTEM) {
          printf(ESTILO_TOTEM);
        }

      } else {
        if (terreno[fila][columna] == SIMBOLO_MAPA_CAMINO) {
          if (juego.camino_visible ||
              (juego.homero.antorcha_encendida &&
               distancia_manhattan(coordenada_personaje, (coordenada_t){fila, columna}) <= DISTANCIA_ILUMINACION_ANTORCHA)) {
            printf(PRINTF_OUTPUT_TEMPLATE, SIMBOLO_MAPA_CAMINO);

          } else {
            printf(PRINTF_OUTPUT_TEMPLATE, SIMBOLO_MAPA_VACIO);
          }

        } else {
          printf(PRINTF_OUTPUT_TEMPLATE, terreno[fila][columna]);
        }
      }
    }
    printf("\n");
  }
}

/*
 * 'nivel' tiene todas sus estructuras válidas.
 * El nivel se dará por ganado cuando el pergamino esté en el altar
 * Devolverá:
 * >  0 si el estado es jugando.
 * >  1 si el estado es ganado.
 */
int estado_nivel(nivel_t nivel, personaje_t homero) {
  if (nivel.tope_camino < 1)
    return 0;

  coordenada_t coordenada_altar = nivel.camino[nivel.tope_camino - 1];
  return homero.recolecto_pergamino && coordenadas_iguales(coordenada_altar, homero.posicion);
}

/*
 * Pre condiciones: El juego deberá estar inicializado previamente con `inicializar_juego `
 * Post condiciones: Devuelve:
 * --> 1 si es ganado
 * --> -1 si es perdido
 * --> 0 si se sigue jugando
 * El juego se dará por ganado cuando Homero lleve todos los pergaminos a sus altares correspondientes.
 * Se dará por perdido si se le termina la vida antes de llevar todos los pergaminos a sus altares.
 */
int estado_juego(juego_t juego) {
  int resultado = 0;
  int indice_nivel_actual = juego.nivel_actual - 1;
  nivel_t nivel_actual = juego.niveles[indice_nivel_actual];
  if (juego.nivel_actual >= MAX_NIVELES && estado_nivel(nivel_actual, juego.homero))
    resultado = 1;
  else if (juego.homero.vidas_restantes <= 0)
    resultado = -1;

  return resultado;
}
