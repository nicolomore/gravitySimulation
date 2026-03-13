#include <cmath>
#include <GL/glut.h>
#include <vector>
#include <iostream>
#include <random>
using namespace std;


class Planet {
    public:
    double mass, radius, acceleration = 0.0, G = 0.05;
    vector<double> position, velocity;
    Planet(double m, double r, vector<double> p, vector<double> v) {
        mass = m;
        radius = r;
        position = p;
        velocity = v;
    }

    void draw() {
        glPushMatrix();
        glTranslated(position[0], position[1], position[2]);
        glColor3f(1.0, 1.0, 1.0);
        glutSolidSphere(radius, 50, 50);
        glPopMatrix();

    }

    void move(double dt, Planet planet) {
        double distancex = planet.position[0] - position[0];
        double distancey = planet.position[1] - position[1];
        double distancez = planet.position[2] - position[2];
        double distance = sqrt(distancex*distancex + distancey*distancey + distancez*distancez);
        double acceleration = G * (planet.mass / (distance * distance));
        vector<double> direction = {distancex / distance, distancey / distance, distancez / distance};
        velocity = {velocity[0] + acceleration * dt * direction[0], velocity[1] + acceleration * dt * direction[1], velocity[2] + acceleration * dt * direction[2]};
        position = {position[0] + velocity[0] * dt, position[1] + velocity[1] * dt, position[2] + velocity[2] * dt};
        glutPostRedisplay();
    }
};

float angleX = 0.0f, angleY = 0.0f;
int lastMouseX, lastMouseY;
bool mouseDown;
double cameraDistance = 30.0;



void mouseClick(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        mouseDown = true;
        lastMouseX = x;
        lastMouseY = y;
    } else {
        mouseDown = false;
    }
    if (button == 3 && state == GLUT_DOWN) {
        cameraDistance += 0.5;
    }else if (button == 4 && state == GLUT_DOWN) {
        cameraDistance -= 0.5;
    }
}

void mouseMove(int x, int y) {
    int dx = x - lastMouseX;
    int dy = y - lastMouseY;

    angleX += dy * 0.2f;
    angleY += dx * 0.2f;

    lastMouseX = x;
    lastMouseY = y;

    glutPostRedisplay();
}

void disegnaAssi(int lunghezza) {
    glDisable(GL_LIGHTING);
    glBegin(GL_LINES);

    glColor3f(1.0, 0.0, 0.0);
    glVertex3d(-lunghezza, 0, 0);
    glVertex3d(lunghezza, 0, 0);

    glColor3f(0.0, 1.0, 0.0);
    glVertex3d(0, -lunghezza, 0);
    glVertex3d(0, lunghezza, 0);

    glColor3f(0.0, 0.0, 1.0);
    glVertex3d(0, 0, -lunghezza);
    glVertex3d(0, 0, lunghezza);
    glEnd();
    glEnable(GL_LIGHTING);
}

void luce() {
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    GLfloat lightPos[] = {5.0f, 5.0f, 5.0f, 0.0f};
    GLfloat lightCol[] = {1.0f, 1.0f, 1.0f, 1.0f};

    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lightCol);

    GLfloat matSpecular[] = {1.0, 1.0, 1.0, 1.0};
    GLfloat matShininess[] = {50.0};
    glMaterialfv(GL_FRONT, GL_SPECULAR, matSpecular);
    glMaterialfv(GL_FRONT, GL_SHININESS, matShininess);

    glEnable(GL_COLOR_MATERIAL);
}

default_random_engine gen(time(NULL));
uniform_real_distribution<double> dist(-2.0, 2.0);

vector<double> startVelocity1 = {dist(gen), dist(gen), dist(gen)};
vector<double> startVelocity2 = {dist(gen), dist(gen), dist(gen)};
Planet stella(10000, 1, {0, 0, 0}, {0, 0, 0});
Planet pianeta2(50, 1, {20, 0, 0}, startVelocity2);

void update(int value) {
    stella.move(0.016, pianeta2);
    pianeta2.move(0.016, stella);
    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    gluLookAt(0.0, 0.0, cameraDistance,   // posizione camera
              (stella.position[0] + pianeta2.position[0]) / 2, (stella.position[1] + pianeta2.position[1]) / 2, (stella.position[2] + pianeta2.position[2]) / 2,   // punto osservato
              0.0, 1.0, 0.0);

    glRotatef(angleX, 1.0, 0.0, 0.0);
    glRotatef(angleY, 0.0, 1.0, 0.0);

    disegnaAssi(40);
    glColor3f(1.0, 1.0, 1.0);
    stella.draw();
    pianeta2.draw();

    glutSwapBuffers();
}



int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Finestra 3D");
    glEnable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    gluPerspective(45.0, 800.0/600.0, 1.0, 100.0);
    glMatrixMode(GL_MODELVIEW);
    glutDisplayFunc(display);
    glutMouseFunc(mouseClick);
    glutMotionFunc(mouseMove);
    glutTimerFunc(16, update, 0);
    luce();

    glutMainLoop();


    return 0;
}