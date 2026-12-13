#include <GL/glut.h>
#include <array>
#include <cmath>

namespace {

constexpr std::array<double, 3> body_color{0.40, 0.48, 0.62};
constexpr std::array<double, 3> head_color{0.85, 0.30, 0.25};
constexpr std::array<double, 3> door_color{0.15, 0.15, 0.18};
constexpr std::array<double, 3> window_color{0.55, 0.80, 0.95};
constexpr std::array<double, 3> leg_color{0.45, 0.45, 0.50};
constexpr std::array<double, 3> foot_color{0.30, 0.30, 0.35};

void set_color(const std::array<double, 3> &color) {
  glColor3d(color.at(0), color.at(1), color.at(2));
}


class Shape {
 public:
  Shape() = default;
  ~Shape() = default;
  virtual void move(double dx, double dy) = 0;
  virtual void draw() const = 0;
};

class Triangle: public Shape {
 public:
  Triangle() = default;
  Triangle(std::array<double, 2> right_down, std::array<double, 2> left_down, std::array<double, 2> up): right_down(right_down), left_down(left_down), up(up) {}
  void move(double dx, double dy) override {
    right_down.at(0) += dx;
    left_down.at(0) += dx;
    up.at(0) += dx;
    right_down.at(1) += dy;
    left_down.at(1) += dy;
    up.at(1) += dy;
  } 
  void draw() const override;
 protected:
  std::array<double, 2> right_down;
  std::array<double, 2> left_down;
  std::array<double, 2> up;
};

class Triangle90: public Triangle {
 public:
  Triangle90() = default;
  Triangle90(std::array<double, 2> low_not_up, std::array<double, 2> low_up, double side_y): Triangle(low_not_up, low_up, {low_up.at(0), low_up.at(1) + side_y}) {}
};

class Triangle60: public Triangle{
 public:
  Triangle60(std::array<double, 2> left_down, double side): Triangle(left_down, {left_down.at(0) + side, left_down.at(1)}, {left_down.at(0) + 0.5 * side, left_down.at(1) + 0.5 * sqrt(3) * side}) {}
};

class Trapezium: public Shape {
 public:
  Trapezium() = default;
  Trapezium(std::array<double, 2> left_down, std::array<double, 2> left_up, double side_low, double side_high): left_down(left_down), left_up(left_up), side_low(side_low), side_high(side_high) {}
  void move(double dx, double dy) override {
    left_up.at(0) += dx;
    left_down.at(0) += dx;
    left_up.at(1) += dy;
    left_down.at(1) += dy;
  }
  void draw() const override;
 protected:
  std::array<double, 2> left_down;
  std::array<double, 2> left_up;
  double side_low;
  double side_high;
};

class Rectangle: public Trapezium {
 public:
  Rectangle() = default;
  Rectangle(std::array<double, 2> left_down, double side_x, double side_y): Trapezium(left_down, {left_down.at(0), left_down.at(1) + side_y}, side_x, side_x) {}
};

class Spacecraft {
 public:
  Spacecraft(double loc_x, double loc_y);
  void move(double dx, double dy);
  void draw() const;
 private:
  std::array<Triangle90, 2> legs;
  Rectangle body;
  Rectangle door;
  std::array<Rectangle, 3> windows;
  Triangle60 head;
  std::array<Trapezium, 2> feets;
};

Spacecraft::Spacecraft(double loc_x, double loc_y): body({loc_x + 0.2, loc_y + 0.1}, 0.35, 1.2), door({loc_x + 0.35, loc_y + 0.6}, 0.05, 0.2), head({loc_x + 0.2, loc_y + 1.3}, 0.35) {
    Triangle90 left_leg({loc_x, loc_y + 0.1}, {loc_x + 0.2, loc_y + 0.1}, 0.6);
    Triangle90 right_leg({loc_x + 0.75, loc_y + 0.1}, {loc_x + 0.55, loc_y + 0.1}, 0.6);
    legs.at(0) = left_leg;
    legs.at(1) = right_leg;
    Trapezium left_foot({loc_x + 0.2, loc_y}, {loc_x + 0.225, loc_y + 0.1}, 0.125, 0.075);
    Trapezium right_foot({loc_x + 0.425, loc_y}, {loc_x + 0.45, loc_y + 0.1}, 0.125, 0.075);
    feets.at(0) = left_foot;
    feets.at(1) = right_foot;
    for (size_t i = 0; i < 3; ++i){
        Rectangle current({loc_x + 0.25 + 0.1 * static_cast<double>(i), loc_y + 0.95}, 0.05, 0.1);
        windows.at(i) = current;
    }
}

void Spacecraft::move(double dx, double dy) {
  for (Triangle90 &leg : legs) {
    leg.move(dx, dy);
  }
  body.move(dx, dy);
  door.move(dx, dy);
  for (Rectangle &window : windows) {
    window.move(dx, dy);
  }
  head.move(dx, dy);
  for (Trapezium &foot : feets) {
    foot.move(dx, dy);
  }
}

void Triangle::draw() const {
  glBegin(GL_TRIANGLES);
  glVertex2d(right_down.at(0), right_down.at(1));
  glVertex2d(left_down.at(0), left_down.at(1));
  glVertex2d(up.at(0), up.at(1));
  glEnd();
}

void Trapezium::draw() const {
  const double x0 = left_down.at(0);
  const double y0 = left_down.at(1);
  const double x1 = left_up.at(0);
  const double y1 = left_up.at(1);

  glBegin(GL_QUADS);
  glVertex2d(x0, y0);
  glVertex2d(x1, y1); 
  glVertex2d(x1 + side_high, y1);
  glVertex2d(x0 + side_low, y0);
  glEnd();
}

void Spacecraft::draw() const {
  set_color(leg_color);
  for (const Triangle90 &leg : legs) {
    leg.draw();
  }

  set_color(body_color);
  body.draw();

  set_color(window_color);
  for (const Rectangle &window : windows) {
    window.draw();
  }

  set_color(door_color);
  door.draw();

  set_color(head_color);
  head.draw();

  set_color(foot_color);
  for (const Trapezium &foot : feets) {
    foot.draw();
  }
}



}  // namespace;

void TimeStep(int n){
    glutTimerFunc(static_cast<unsigned int>(abs(n)), TimeStep, n);glutPostRedisplay();
}

void glDraw(){
    double static x = -0.25, y = 0.0;
    bool static flag = true;
    Spacecraft spacecraft({x,y});
    if (y < 1.0 && flag){
        spacecraft.move(0.0, 0.01);
        y += 0.01;
    } else if (y > -1.0){
        spacecraft.move(0.0, - 0.01);
        y -= 0.01;
        flag = false;
    } else{
        flag = true;
    }
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    spacecraft.draw(); glutSwapBuffers(); glFlush();
}

int main(int argc, char*argv[]){
    glutInit(&argc, argv);
// glutInitWindowSize(500,500);
    glutInitDisplayMode(GLUT_RGB| GLUT_DOUBLE);
    glutCreateWindow("spacecraft");
    glClearColor(1.0, 1.0, 1.0, 0.0); glClear(GL_COLOR_BUFFER_BIT);
    glutDisplayFunc(glDraw);glutTimerFunc(25, TimeStep, 25);
    glutMainLoop();
    return 0;
}
