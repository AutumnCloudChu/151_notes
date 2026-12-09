#include "figures.h"
#include <GL/glut.h>

Shape::~Shape() {}

Rectangle::Rectangle(Point pt1, Point pt2, float red, float green, float blue) {
  p1 = pt1;
  p2 = pt2;
  r = red;
  g = green;
  b = blue;
}

void Rectangle::draw() {
  glColor3f(r, g, b);
  glBegin(GL_QUADS);
  glVertex2d(p1.x, p1.y);
  glVertex2d(p2.x, p1.y);
  glVertex2d(p2.x, p2.y);
  glVertex2d(p1.x, p2.y);
  glEnd();
}

Triangle::Triangle(Point pt1, Point pt2, Point pt3, float red, float green,
                   float blue) {
  p1 = pt1;
  p2 = pt2;
  p3 = pt3;
  r = red;
  g = green;
  b = blue;
}

void Triangle::draw() {
  glColor3f(r, g, b);
  glBegin(GL_TRIANGLE_STRIP);
  glVertex2d(p1.x, p1.y);
  glVertex2d(p2.x, p2.y);
  glVertex2d(p3.x, p3.y);
  glEnd();
}
