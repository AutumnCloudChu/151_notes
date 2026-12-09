#include "home.h"
#include <GL/glut.h>

void TimeStep(int n) {
  glutTimerFunc(n, TimeStep, n);
  glutPostRedisplay();
}

void glDraw() {
  double static width = 1, height = 1.5, owidth = .175;
  Home zh({0, -.25}, width, height, owidth);
  zh.zoom(&width, &height, &owidth);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  zh.draw();
  glutSwapBuffers();
  glFlush();
}

int main(int argc, char *argv[]) {
  glutInit(&argc, argv);
  //	glutInitWindowSize(500, 500);
  glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE);
  glutCreateWindow("Home sweet home");
  glClearColor(1.0, 1.0, 1.0, 0.0);
  glClear(GL_COLOR_BUFFER_BIT);
  glutDisplayFunc(glDraw);
  glutTimerFunc(25, TimeStep, 25);
  glutMainLoop();
}
