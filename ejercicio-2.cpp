#include <GL/glut.h>
#include <stdlib.h>

float camX = 0.0f;
float camY = 5.0f;
float camZ = 15.0f;

void init() {
  glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
  glEnable(GL_DEPTH_TEST);
}

void reshape(int w, int h) {
  if (h == 0) h = 1;
  glViewport(0, 0, w, h);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  float aspect = (float)w / (float)h;
  gluPerspective(45.0, aspect, 1.0, 100.0);
  glMatrixMode(GL_MODELVIEW);
}

void display() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glLoadIdentity();

  gluLookAt(camX, camY, camZ,
            0.0, 0.0, 0.0,
            0.0, 1.0, 0.0);

  glColor3f(1.0f, 0.5f, 0.0f);
  glutWireTeapot(2.0);

  glColor3f(0.3f, 0.3f, 0.3f);
  glBegin(GL_LINES);
  for(int i=-10; i<=10; ++i) {
      glVertex3f(i, -2.0f, -10.0f);
      glVertex3f(i, -2.0f, 10.0f);
      glVertex3f(-10.0f, -2.0f, i);
      glVertex3f(10.0f, -2.0f, i);
  }
  glEnd();

  glFlush();
}

void keyboard(unsigned char key, int x, int y) {
  float step = 0.5f;
  switch (key) {
    case 'w': case 'W': camY += step; break;
    case 's': case 'S': camY -= step; break;
    case 'a': case 'A': camX -= step; break;
    case 'd': case 'D': camX += step; break;
    case 'q': case 'Q': case '+': camZ -= step; break;
    case 'e': case 'E': case '-': camZ += step; break;
    case 27: exit(0); break;
  }
  glutPostRedisplay();
}

int main(int argc, char **argv) {
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB | GLUT_DEPTH);
  glutInitWindowSize(800, 600);
  glutInitWindowPosition(100, 100);
  glutCreateWindow("Camara Controlable");

  init();

  glutDisplayFunc(display);
  glutReshapeFunc(reshape);
  glutKeyboardFunc(keyboard);

  glutMainLoop();

  return 0;
}
