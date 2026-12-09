#ifndef __FIGURES_H__
#define __FIGURES_H__

struct Point {
  double x, y;
};

class Shape {
 public:
  virtual void draw() = 0;
  virtual ~Shape() = 0;

 protected:
  float r, g, b;
};

class Rectangle : public Shape {
 public:
  Rectangle(Point pt1 = {-0.5, -0.5}, Point pt2 = {0.5, 0.5}, float r = 0,
            float g = 0, float b = 0);
  void draw();

 private:
  Point p1, p2;
};

class Triangle : public Shape {
 public:
  Triangle(Point pt1 = {-0.5, -0.5}, Point pt2 = {0.5, -0.5}, Point pt3 = {0, 0.5},
           float r = 0, float g = 0, float b = 0);
  void draw();

 private:
  Point p1, p2, p3;
};
#endif
