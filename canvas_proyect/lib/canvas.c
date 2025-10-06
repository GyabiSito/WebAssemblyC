
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <emscripten.h>

#define NUM_CIRCLES 500

struct Circle
{
  int x;  // Coordinate x
  int y;  // Coordinate y
  int r;  // Circle radius
  int cr; // Color - RED
  int cg; // Color - GREEN
  int cb; // Color - BLUE
};

// Circle Animation Data Struct
struct CircleAnimationData
{
  int x;  // Coordinate x
  int y;  // Coordinate y
  int r;  // Circle radius
  int xv; // Velocity x
  int yv; // Velocity y
  int xd; // Direction x (1 = forward)
  int yd; // Direction y (1 = forward)
};

struct Circle circles[NUM_CIRCLES];
struct CircleAnimationData animationData[NUM_CIRCLES];

int getRand(max)
{
  return (rand() % max);
}

// Inicializa círculos y comienza renderizado JS
int main()
{

  // Aleatoriza la semilla
  srand(time(NULL));

  // Inicializa círculos
  for (int i = 0; i < NUM_CIRCLES; i++)
  {

    int radius = getRand(50);

    // Posiciones iniciales
    int x = getRand(1000) + radius;
    int y = getRand(1000) + radius;

    // Hace las coordenadas dentro del canvas
    animationData[i].x = x;
    animationData[i].y = y;
    animationData[i].r = radius;
    animationData[i].xv = getRand(10);
    animationData[i].yv = getRand(10);
    animationData[i].xd = 1;
    animationData[i].yd = 1;

    // Inicializa círculos - i
    circles[i].x = x;
    circles[i].y = y;
    circles[i].r = radius;
    circles[i].cr = getRand(255);
    circles[i].cg = getRand(255);
    circles[i].cb = getRand(255);
  }

  // Empieza el renderizado en JS
  EM_ASM({ render($0, $1); }, NUM_CIRCLES * 6, 6);
}

// Retorna puntero a los círculos actualizados
struct Circle *getCircles(int canvasWidth, int canvasHeight)
{

  // Actualiza la posición de los círculos
  for (int i = 0; i < NUM_CIRCLES; i++)
  {

    // Collision DERECHA - set x direction backwards 0
    if ((animationData[i].x + animationData[i].r) >= canvasWidth)
      animationData[i].xd = 0;

    // Collision IZQUIERDA - set x direction forwards 1
    if ((animationData[i].x - animationData[i].r) <= 0)
      animationData[i].xd = 1;

    // Collision SUPERIOR - set y direction forwards 1
    if ((animationData[i].y - animationData[i].r) <= 0)
      animationData[i].yd = 1;

    // Collision INFERIOR - set y direction backwards 0
    if ((animationData[i].y + animationData[i].r) >= canvasHeight)
      animationData[i].yd = 0;

    // Mueve círculo en dirección especificada
    if (animationData[i].xd == 1)
    {
      animationData[i].x += animationData[i].xv;
    }
    else
    {
      animationData[i].x -= animationData[i].xv;
    }
    if (animationData[i].yd == 1)
    {
      animationData[i].y += animationData[i].yv;
    }
    else
    {
      animationData[i].y -= animationData[i].yv;
    }

    // Actualiza círculos
    circles[i].x = animationData[i].x;
    circles[i].y = animationData[i].y;
  }

  // Retorna puntero a los círculos actualizados
  return circles;
}
