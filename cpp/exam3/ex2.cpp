#include <iostream>
#include <array>
#include <cstddef>
#include <GL/glut.h>
#include <cmath>

namespace {

#include <GL/glut.h>

constexpr std::array<double, 3> body_color{0.85, 0.60, 0.10};
constexpr std::array<double, 3> window_color{0.55, 0.75, 0.95};
constexpr std::array<double, 3> wheel_color{0.15, 0.15, 0.18};

constexpr double pi_value = 3.14159265358979323846;
constexpr int segment = 64;

void set_color(const std::array<double, 3> &color) {
  glColor3d(color.at(0), color.at(1), color.at(2));
}

class Shape {
 public:
  Shape() = default;
  virtual void draw() const = 0;
  virtual void move(double dx, double dy) = 0;
};

class Rectangle: public Shape {
 public:
  Rectangle() = default;
  Rectangle(std::array<double, 2> loc, double side_x, double side_y);
  void move(double dx, double dy) override;
  void draw() const override;
 protected:
  std::array<double, 2> left_down_loc;
  double side_x;
  double side_y;
};

class Square: public Rectangle {
 public:
  Square() = default;
  Square(std::array<double, 2> loc, double side);
};

class Circle: public Shape {
 public:
  Circle() = default;
  Circle(std::array<double, 2> loc, double radius);
  void draw() const override;
  void move(double dx, double dy) override;
 private:
  std::array<double, 2> loc;
  double radius;
};

class Bus {
 public:
  Bus(std::array<double, 2> loc);
  void move(double dx, double dy);
  void draw() const;
  double position() const { return loc.at(0); }
 private:
  std::array<double, 2> loc;
  std::array<Square, 6> windows;
  Square front_window;
  Rectangle body;
  std::array<Circle, 2> wheels;
};

Rectangle::Rectangle(std::array<double, 2> loc, double side_x, double side_y): left_down_loc(loc), side_x(side_x), side_y(side_y) {}

void Rectangle::draw() const {
  const double x0 = left_down_loc.at(0);
  const double y0 = left_down_loc.at(1);

  glBegin(GL_QUADS);
  glVertex2d(x0, y0);
  glVertex2d(x0 + side_x, y0);
  glVertex2d(x0 + side_x, y0 + side_y);
  glVertex2d(x0, y0 + side_y);
  glEnd();
}

void Rectangle::move(double dx, double dy){
  left_down_loc.at(0) += dx;
  left_down_loc.at(1) += dy;
}

Square::Square(std::array<double, 2> loc, double side): Rectangle(loc, side, side) {}

Circle::Circle(std::array<double, 2> loc, double radius): loc(loc), radius(radius) {}

void Circle::draw() const {
  glBegin(GL_TRIANGLE_FAN);
  glVertex2d(loc.at(0), loc.at(1));
  for (int i = 0; i <= segment; ++i) {
    const double angle = 2.0 * pi_value * static_cast<double>(i) /
                         static_cast<double>(segment);
    glVertex2d(loc.at(0) + (radius * std::cos(angle)),
               loc.at(1) + (radius * std::sin(angle)));
  }
  glEnd();
}

void Circle::move(double dx, double dy) {
    loc.at(0) += dx;
    loc.at(1) += dy;
}

Bus::Bus(std::array<double, 2> loc):loc(loc), front_window({loc.at(0) + 1.225, loc.at(1) + 0.275}, 0.225), body({loc.at(0), loc.at(1) + 0.1}, 1.45, 0.4) {
    for (std::size_t i = 0; i < 6; ++i){
        Square current({loc.at(0) + 0.025 + 0.2 * static_cast<double>(i), loc.at(1) + 0.3}, 0.175);
        windows.at(i) = current;
    }
    Circle left_wheel({loc.at(0) + 0.25, loc.at(1) + 0.1}, 0.1);
    Circle righ_wheel({loc.at(0) + 1.2, loc.at(1) + 0.1}, 0.1);
    wheels.at(0) = left_wheel;
    wheels.at(1) = righ_wheel;
}

void Bus::move(double dx, double dy) {
    loc.at(0) += dx;
    loc.at(1) += dy;
    body.move(dx, dy);
    front_window.move(dx, dy);
    for (Square &window : windows) {
        window.move(dx, dy);
    }
    for (Circle &wheel : wheels) {
        wheel.move(dx, dy);
    }
}

void Bus::draw() const {
  set_color(body_color);
  body.draw();

  set_color(window_color);
  for (const Square &window : windows) {
    window.draw();
  }
  front_window.draw();

  set_color(wheel_color);
  for (const Circle &wheel : wheels) {
    wheel.draw();
  }
}

}  // namespace

void TimeStep(int n){
    glutTimerFunc(static_cast<unsigned int>(abs(n)), TimeStep, n);glutPostRedisplay();
}

void glDraw(){
    double static x = 0.0, y = 0.0;
    bool static flag = true;
    Bus bus({x,y});
    if (x < 1.0 && flag){
        bus.move(0.01, 0.0);
        x += 0.01;
    } else if (x > -1.0){
        bus.move(-0.01, 0.0);
        x -= 0.01;
        flag = false;
    } else{
        flag = true;
    }
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    bus.draw(); glutSwapBuffers(); glFlush();
}

int main(int argc, char*argv[]){
    glutInit(&argc, argv);
// glutInitWindowSize(500,500);
    glutInitDisplayMode(GLUT_RGB| GLUT_DOUBLE);
    glutCreateWindow("Bus");
    glClearColor(1.0, 1.0, 1.0, 0.0); glClear(GL_COLOR_BUFFER_BIT);
    glutDisplayFunc(glDraw);glutTimerFunc(25, TimeStep, 25);
    glutMainLoop();
    return 0;
}