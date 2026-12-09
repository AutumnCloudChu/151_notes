#ifndef __HOME_H__
#define __HOME_H__
#include "figures.h"
class Home {
public:
  Home(Point pt1 = {0, -0.25}, double width = 1, double height = 1.3,
       double owidth = .175);
  ~Home();
  void draw();
  void zoom(double *width, double *height, double *owidth);

private:
  Point p;
  double w, h, o;
  Shape *sh[5];
  void zoomout(double *width, double *height, double *owidth);
  void zoomin(double *width, double *height, double *owidth);
  void paint(float *r, float *g, float *b);
};
#endif
