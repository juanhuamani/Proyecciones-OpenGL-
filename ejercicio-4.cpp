#include <GL/glut.h>

float rotX = -20.0f;
float rotY = 30.0f;
float zoom = -12.0f;

int prevMouseX = 0;
int prevMouseY = 0;
bool mouseLeftDown = false;

void init() {
  glClearColor(0.05f, 0.05f, 0.1f, 1.0f);
  glEnable(GL_DEPTH_TEST);

  glEnable(GL_LIGHTING);
  glEnable(GL_LIGHT0);

  GLfloat lightPos[] = {5.0f, 8.0f, 5.0f, 1.0f};
  GLfloat lightAmbient[] = {0.1f, 0.1f, 0.15f, 1.0f};
  GLfloat lightDiffuse[] = {1.0f, 0.95f, 0.8f, 1.0f};
  GLfloat lightSpecular[] = {0.6f, 0.6f, 0.6f, 1.0f};

  glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
  glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbient);
  glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiffuse);
  glLightfv(GL_LIGHT0, GL_SPECULAR, lightSpecular);

  glEnable(GL_COLOR_MATERIAL);
  glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

  GLfloat globalAmbient[] = {0.05f, 0.05f, 0.1f, 1.0f};
  glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmbient);
}

void reshape(int w, int h) {
  if (h == 0) h = 1;
  glViewport(0, 0, w, h);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  float aspect = (float)w / (float)h;
  gluPerspective(45.0, aspect, 0.1, 100.0);
  glMatrixMode(GL_MODELVIEW);
}

void drawArrow(float r, float g, float b, float length) {
  float headLen = length * 0.15f;
  float headRad = length * 0.06f;
  float shaftRad = length * 0.025f;

  glColor3f(r, g, b);

  GLUquadric* q = gluNewQuadric();
  glPushMatrix();
  glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
  gluCylinder(q, shaftRad, shaftRad, length - headLen, 16, 1);
  glTranslatef(0.0f, 0.0f, length - headLen);
  gluCylinder(q, headRad, 0.0f, headLen, 16, 1);
  glPopMatrix();
  gluDeleteQuadric(q);
}

void drawAxisGizmo(float length) {
  glDisable(GL_LIGHTING);

  glPushMatrix();

  glLineWidth(3.0f);
  glBegin(GL_LINES);
  glColor3f(1.0f, 0.0f, 0.0f);
  glVertex3f(0.0f, 0.0f, 0.0f);
  glVertex3f(length, 0.0f, 0.0f);
  glColor3f(0.0f, 1.0f, 0.0f);
  glVertex3f(0.0f, 0.0f, 0.0f);
  glVertex3f(0.0f, length, 0.0f);
  glColor3f(0.0f, 0.0f, 1.0f);
  glVertex3f(0.0f, 0.0f, 0.0f);
  glVertex3f(0.0f, 0.0f, length);
  glEnd();
  glLineWidth(1.0f);

  drawArrow(1.0f, 0.0f, 0.0f, length);
  glPushMatrix();
  glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
  drawArrow(0.0f, 1.0f, 0.0f, length);
  glPopMatrix();
  glPushMatrix();
  glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);
  drawArrow(0.0f, 0.0f, 1.0f, length);
  glPopMatrix();

  glPopMatrix();

  glEnable(GL_LIGHTING);
}

void drawGrid() {
  glDisable(GL_LIGHTING);
  glColor3f(0.15f, 0.15f, 0.25f);
  glBegin(GL_LINES);
  for (int i = -8; i <= 8; ++i) {
    glVertex3f((float)i, -0.01f, -8.0f);
    glVertex3f((float)i, -0.01f, 8.0f);
    glVertex3f(-8.0f, -0.01f, (float)i);
    glVertex3f(8.0f, -0.01f, (float)i);
  }
  glEnd();
  glEnable(GL_LIGHTING);
}

void drawScene() {
  drawGrid();

  GLfloat matSpecular[] = {0.8f, 0.8f, 0.8f, 1.0f};
  GLfloat matShininess[] = {50.0f};

  glPushMatrix();
  glTranslatef(-3.0f, 0.5f, -2.0f);
  glColor3f(0.9f, 0.2f, 0.2f);
  glMaterialfv(GL_FRONT, GL_SPECULAR, matSpecular);
  glMaterialfv(GL_FRONT, GL_SHININESS, matShininess);
  glutSolidCube(1.0f);
  glPopMatrix();

  glPushMatrix();
  glTranslatef(0.0f, 1.5f, 3.0f);
  glColor3f(0.6f, 0.6f, 0.6f);
  glMaterialfv(GL_FRONT, GL_SPECULAR, matSpecular);
  glMaterialfv(GL_FRONT, GL_SHININESS, matShininess);
  glutSolidTeapot(0.7f);
  glPopMatrix();

  glPushMatrix();
  glTranslatef(3.0f, 0.3f, -2.0f);
  glColor3f(0.2f, 0.3f, 0.9f);
  glMaterialfv(GL_FRONT, GL_SPECULAR, matSpecular);
  glMaterialfv(GL_FRONT, GL_SHININESS, matShininess);
  glutSolidTorus(0.25f, 0.6f, 24, 48);
  glPopMatrix();
}

void display() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glLoadIdentity();

  glTranslatef(0.0f, 0.0f, zoom);
  glRotatef(rotX, 1.0f, 0.0f, 0.0f);
  glRotatef(rotY, 0.0f, 1.0f, 0.0f);

  drawScene();

  drawAxisGizmo(2.5f);

  glutSwapBuffers();
}

void mouseMotion(int x, int y) {
  if (mouseLeftDown) {
    int dx = x - prevMouseX;
    int dy = y - prevMouseY;
    rotY += dx * 0.5f;
    rotX += dy * 0.5f;
    glutPostRedisplay();
  }
  prevMouseX = x;
  prevMouseY = y;
}

void mouseButton(int button, int state, int x, int y) {
  if (button == GLUT_LEFT_BUTTON) {
    if (state == GLUT_DOWN) {
      mouseLeftDown = true;
      prevMouseX = x;
      prevMouseY = y;
    } else {
      mouseLeftDown = false;
    }
  }
  if (state == GLUT_DOWN) {
    if (button == 3) {
      zoom += 0.5f;
    } else if (button == 4) {
      zoom -= 0.5f;
    }
    if (zoom > -2.0f) zoom = -2.0f;
    if (zoom < -25.0f) zoom = -25.0f;
    glutPostRedisplay();
  }
}

void keyboard(unsigned char key, int x, int y) {
  if (key == 27) exit(0);
}

int main(int argc, char **argv) {
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
  glutInitWindowSize(800, 600);
  glutInitWindowPosition(100, 100);
  glutCreateWindow("Camara Trackball - Gizmo de Ejes");

  init();

  glutDisplayFunc(display);
  glutReshapeFunc(reshape);
  glutMotionFunc(mouseMotion);
  glutMouseFunc(mouseButton);
  glutKeyboardFunc(keyboard);

  glutMainLoop();

  return 0;
}
