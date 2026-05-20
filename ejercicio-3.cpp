#include <GL/glut.h>
#include <cmath>

float angleSun = 0.0f;
float angleMercury = 0.0f;
float angleVenus = 0.0f;
float angleEarth = 0.0f;
float angleMars = 0.0f;
float angleJupiter = 0.0f;
float angleSaturn = 0.0f;
float angleUranus = 0.0f;
float angleNeptune = 0.0f;

float earthX = 0.0f;
float earthY = 0.0f;
float earthZ = 0.0f;

float camAngle = 0.0f;
float camDistance = 8.0f;
float camHeight = 5.0f;

void init() {
  glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
  glEnable(GL_DEPTH_TEST);

  glEnable(GL_LIGHTING);
  glEnable(GL_LIGHT0);

  GLfloat lightAmbient[] = {0.15f, 0.15f, 0.15f, 1.0f};
  GLfloat lightDiffuse[] = {1.0f, 1.0f, 0.9f, 1.0f};
  GLfloat lightSpecular[] = {0.5f, 0.5f, 0.5f, 1.0f};

  glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbient);
  glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiffuse);
  glLightfv(GL_LIGHT0, GL_SPECULAR, lightSpecular);

  glEnable(GL_COLOR_MATERIAL);
  glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
}

void reshape(int w, int h) {
  if (h == 0)
    h = 1;
  glViewport(0, 0, w, h);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  float aspect = (float)w / (float)h;
  gluPerspective(45.0, aspect, 0.1, 200.0);
  glMatrixMode(GL_MODELVIEW);
}

void drawOrbit(float radius) {
  glDisable(GL_LIGHTING);
  glColor3f(0.3f, 0.3f, 0.3f);
  glLineWidth(1.0);
  glBegin(GL_LINE_LOOP);
  for (int i = 0; i < 100; i++) {
    float theta = 2.0f * 3.14159f * (float)i / 100.0f;
    glVertex3f(cos(theta) * radius, 0.0f, sin(theta) * radius);
  }
  glEnd();
  glEnable(GL_LIGHTING);
}

void drawPlanet(float radius, float r, float g, float b) {
  glColor3f(r, g, b);
  glutSolidSphere(radius, 20, 20);
}

void display() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glLoadIdentity();

  earthX = cos(angleEarth) * 5.0f;
  earthY = 0.0f;
  earthZ = sin(angleEarth) * 5.0f;

  float camX = earthX + cos(camAngle) * camDistance;
  float camY = earthY + camHeight;
  float camZ = earthZ + sin(camAngle) * camDistance;

  gluLookAt(camX, camY, camZ, earthX, earthY, earthZ, 0.0, 1.0, 0.0);

  GLfloat lightPos[] = {0.0f, 0.0f, 0.0f, 1.0f};
  glLightfv(GL_LIGHT0, GL_POSITION, lightPos);

  glDisable(GL_LIGHTING);
  glColor3f(1.0f, 1.0f, 0.0f);
  glutSolidSphere(1.5f, 30, 30);
  glEnable(GL_LIGHTING);

  drawOrbit(2.5f);
  glPushMatrix();
  glTranslatef(cos(angleMercury) * 2.5f, 0.0f, sin(angleMercury) * 2.5f);
  drawPlanet(0.2f, 0.6f, 0.6f, 0.6f);
  glPopMatrix();

  drawOrbit(3.5f);
  glPushMatrix();
  glTranslatef(cos(angleVenus) * 3.5f, 0.0f, sin(angleVenus) * 3.5f);
  drawPlanet(0.35f, 0.9f, 0.7f, 0.5f);
  glPopMatrix();

  drawOrbit(5.0f);
  glPushMatrix();
  glTranslatef(earthX, earthY, earthZ);
  drawPlanet(0.4f, 0.2f, 0.5f, 1.0f);
  glPopMatrix();

  drawOrbit(6.5f);
  glPushMatrix();
  glTranslatef(cos(angleMars) * 6.5f, 0.0f, sin(angleMars) * 6.5f);
  drawPlanet(0.3f, 1.0f, 0.3f, 0.2f);
  glPopMatrix();

  drawOrbit(8.5f);
  glPushMatrix();
  glTranslatef(cos(angleJupiter) * 8.5f, 0.0f, sin(angleJupiter) * 8.5f);
  drawPlanet(0.8f, 0.8f, 0.6f, 0.4f);
  glPopMatrix();

  drawOrbit(10.5f);
  glPushMatrix();
  glTranslatef(cos(angleSaturn) * 10.5f, 0.0f, sin(angleSaturn) * 10.5f);
  drawPlanet(0.7f, 0.9f, 0.8f, 0.5f);
  glPopMatrix();

  drawOrbit(12.5f);
  glPushMatrix();
  glTranslatef(cos(angleUranus) * 12.5f, 0.0f, sin(angleUranus) * 12.5f);
  drawPlanet(0.5f, 0.5f, 0.8f, 0.9f);
  glPopMatrix();

  drawOrbit(14.5f);
  glPushMatrix();
  glTranslatef(cos(angleNeptune) * 14.5f, 0.0f, sin(angleNeptune) * 14.5f);
  drawPlanet(0.45f, 0.3f, 0.4f, 0.9f);
  glPopMatrix();

  glutSwapBuffers();
}

void update(int value) {
  angleSun += 0.005f;
  angleMercury += 0.02f;
  angleVenus += 0.025f;
  angleEarth += 0.01f;
  angleMars += 0.008f;
  angleJupiter += 0.004f;
  angleSaturn += 0.003f;
  angleUranus += 0.002f;
  angleNeptune += 0.001f;
  camAngle += 0.015f;

  glutPostRedisplay();
  glutTimerFunc(16, update, 0);
}

void keyboard(unsigned char key, int x, int y) {
  switch (key) {
  case '+':
  case '=':
    camDistance -= 0.5f;
    break;
  case '-':
    camDistance += 0.5f;
    break;
  case 'w':
  case 'W':
    camHeight += 0.5f;
    break;
  case 's':
  case 'S':
    camHeight -= 0.5f;
    break;
  case 27:
    exit(0);
    break;
  }
  if (camDistance < 2.0f)
    camDistance = 2.0f;
  if (camHeight < 0.5f)
    camHeight = 0.5f;
  glutPostRedisplay();
}

int main(int argc, char **argv) {
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
  glutInitWindowSize(800, 600);
  glutInitWindowPosition(100, 100);
  glutCreateWindow("Sistema Solar - Camara sigue a la Tierra");

  init();

  glutDisplayFunc(display);
  glutReshapeFunc(reshape);
  glutKeyboardFunc(keyboard);
  glutTimerFunc(16, update, 0);

  glutMainLoop();

  return 0;
}
