#include "home.h"
#include <cstdlib>
#include <ctime>

Home::Home(Point pt1, double width, double height, double owidth) {
  float r, g, b;
  Point p1, p2, p3;

  /* init */
  p = pt1;
  w = width;
  h = height;
  o = owidth;
  srand((unsigned int)time(NULL));

  /* body */
  p1 = {p.x - w / 2, p.y - w / 2};
  p2 = {p.x + w / 2, p.y + w / 2};
  paint(&r, &g, &b);
  sh[0] = new Rectangle(p1, p2, r, g, b);

  /* door */
  p1 = {p.x - o, p.y - w / 2};
  p2 = {p.x + o, p.y};
  paint(&r, &g, &b);
  sh[1] = new Rectangle(p1, p2, r, g, b);

  /* left window */
  p1 = {p.x - 2 * o, p.y + o};
  p2 = {p.x - o, p.y + 2 * o};
  paint(&r, &g, &b);
  sh[2] = new Rectangle(p1, p2, r, g, b);

  /* right window */
  p1 = {p.x + w / 2 - 2 * o, p.y + o};
  p2 = {p.x + w / 2 - o, p.y + 2 * o};
  paint(&r, &g, &b);
  sh[3] = new Rectangle(p1, p2, r, g, b);

  /* roof */
  p1 = {p.x, p.y + h - w / 2};
  p2 = {p.x - w / 2, p.y + w / 2};
  p3 = {p.x + w / 2, p.y + w / 2};
  paint(&r, &g, &b);
  sh[4] = new Triangle(p1, p2, p3, r, g, b);
}

Home::~Home() {
  for (int i = 0; i < 5; i++)
    delete sh[i];
}

void Home::draw() {
  for (int i = 0; i < 5; i++)
    sh[i]->draw();
}

void Home::zoom(double *width, double *height, double *owidth) {
  int static flag = 0;
  if (h >= 0.1 && flag == 0)
    zoomout(width, height, owidth);
  else if (h <= 2) {
    flag = 1;
    zoomin(width, height, owidth);
  } else
    flag = 0;
}

void Home::zoomout(double *width, double *height, double *owidth) {
  h /= 1.01;
  *height = h;
  w /= 1.01;
  *width = w;
  o /= 1.01;
  *owidth = o;
}

void Home::zoomin(double *width, double *height, double *owidth) {
  h *= 1.01;
  *height = h;
  w *= 1.01;
  *width = w;
  o *= 1.01;
  *owidth = o;
}

void Home::paint(float *r, float *g, float *b) {
  *r = (float)rand() / (float)RAND_MAX;
  *g = (float)rand() / (float)RAND_MAX;
  *b = (float)rand() / (float)RAND_MAX;
}
