#include <GL/glut.h>

void init() {
  glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
  glEnable(GL_DEPTH_TEST);
}

bool usarPerspectiva = false;

void reshape(int w, int h) {
  if (h == 0)
    h = 1;
  glViewport(0, 0, w, h);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();

  float aspect = (float)w / (float)h;

  if (usarPerspectiva) {
    gluPerspective(45.0, aspect, 1.0, 50.0);
  } else {
    if (w <= h)
      glOrtho(-6.0, 6.0, -6.0 / aspect, 6.0 / aspect, -20.0, 20.0);
    else
      glOrtho(-6.0 * aspect, 6.0 * aspect, -6.0, 6.0, -20.0, 20.0);
  }

  glMatrixMode(GL_MODELVIEW);
}

void display() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glLoadIdentity();

  gluLookAt(5.0, 5.0, 15.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);

  glPushMatrix();
  glTranslatef(-4.0f, 0.0f, 2.0f);
  glColor3f(1.0f, 0.2f, 0.2f);
  glutWireCube(2.0);
  glPopMatrix();

  glPushMatrix();
  glTranslatef(0.0f, 0.0f, 2.0f);
  glColor3f(0.2f, 1.0f, 0.2f);
  glutWireSphere(1.2, 16, 16);
  glPopMatrix();

  glPushMatrix();
  glTranslatef(4.0f, 0.0f, 2.0f);
  glColor3f(0.2f, 0.2f, 1.0f);
  glutWireTorus(0.4, 1.0, 16, 16);
  glPopMatrix();

  glPushMatrix();
  glTranslatef(-4.0f, 0.0f, -6.0f);
  glColor3f(0.6f, 0.1f, 0.1f);
  glutWireCube(2.0);
  glPopMatrix();

  glPushMatrix();
  glTranslatef(0.0f, 0.0f, -6.0f);
  glColor3f(0.1f, 0.6f, 0.1f);
  glutWireSphere(1.2, 16, 16);
  glPopMatrix();

  glPushMatrix();
  glTranslatef(4.0f, 0.0f, -6.0f);
  glColor3f(0.1f, 0.1f, 0.6f);
  glutWireTorus(0.4, 1.0, 16, 16);
  glPopMatrix();

  glFlush();
}

void keyboard(unsigned char key, int x, int y) {
  if (key == 'p' || key == 'P' || key == ' ') {
    usarPerspectiva = !usarPerspectiva;
    reshape(glutGet(GLUT_WINDOW_WIDTH), glutGet(GLUT_WINDOW_HEIGHT));
    glutPostRedisplay();
  } else if (key == 27) {
    exit(0);
  }
}

int main(int argc, char **argv) {
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB | GLUT_DEPTH);
  glutInitWindowSize(800, 600);
  glutInitWindowPosition(100, 100);
  glutCreateWindow("Proyeccion 3D - Presiona Espacio o 'p' para alternar");

  init();

  glutDisplayFunc(display);
  glutReshapeFunc(reshape);
  glutKeyboardFunc(keyboard);

  glutMainLoop();

  return 0;
}
