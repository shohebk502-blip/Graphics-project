#include <windows.h>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <stdlib.h>

// ================= ROBOT =================

// Robot Rotation
float degreeX = 0;
float degreeY = 0;
float degreeZ = 0;

// Robot Translation
float transX = -5, transY = 0, transZ = -18;

// Robot Scaling
float scale = 1.0;

// ================= CAMERA =================

float camX = 0;
float camY = 0;
float camZ = 0;

// ================= OBJECT ROTATION =================

float cubeRot = 0;
float sphereRot = 0;
float cylinderRot = 0;

// Rotating object animation
float orbitRotate = 0;

// ================= RESIZE =================

static void resize(int width, int height)
{
    const float ar = (float) width / (float) height;

    glViewport(0,0,width,height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    glFrustum(-ar, ar, -1.0, 1.0, 2.0, 100.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// ================= CUBE =================

void Quads()
{
    glBegin(GL_QUADS);

    // Front
    glColor3f(1,0,0);
    glVertex3f(0,1,0);
    glVertex3f(1,1,0);
    glVertex3f(1,0,0);
    glVertex3f(0,0,0);

    // Left
    glColor3f(1,1,0);
    glVertex3f(0,1,1);
    glVertex3f(0,1,0);
    glVertex3f(0,0,0);
    glVertex3f(0,0,1);

    // Back
    glColor3f(0,0,1);
    glVertex3f(1,1,1);
    glVertex3f(0,1,1);
    glVertex3f(0,0,1);
    glVertex3f(1,0,1);

    // Right
    glColor3f(0,1,0);
    glVertex3f(1,1,0);
    glVertex3f(1,1,1);
    glVertex3f(1,0,1);
    glVertex3f(1,0,0);

    // Bottom
    glColor3f(1,0,1);
    glVertex3f(1,0,1);
    glVertex3f(0,0,1);
    glVertex3f(0,0,0);
    glVertex3f(1,0,0);

    // Top
    glColor3f(0,1,1);
    glVertex3f(1,1,0);
    glVertex3f(0,1,0);
    glVertex3f(0,1,1);
    glVertex3f(1,1,1);

    glEnd();
}

// ================= DISPLAY =================

static void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glLoadIdentity();

    // Camera
    glTranslatef(camX, camY, camZ);

    // =================================================
    // ROBOT
    // =================================================

    glPushMatrix();

    glTranslatef(transX, transY, transZ);

    glRotatef(degreeX,1,0,0);
    glRotatef(degreeY,0,1,0);
    glRotatef(degreeZ,0,0,1);

    glScalef(scale,scale,scale);

    // BODY
    glPushMatrix();
    glScalef(1.5,2.0,0.5);
    Quads();
    glPopMatrix();

    // HEAD
    glPushMatrix();
    glTranslatef(0.25,2.2,0);
    Quads();
    glPopMatrix();

    // LEFT ARM
    glPushMatrix();
    glTranslatef(-0.7,0.5,0);
    glScalef(0.5,1.5,0.5);
    Quads();
    glPopMatrix();

    // RIGHT ARM
    glPushMatrix();
    glTranslatef(1.7,0.5,0);
    glScalef(0.5,1.5,0.5);
    Quads();
    glPopMatrix();

    // LEFT LEG
    glPushMatrix();
    glTranslatef(0.2,-1.7,0);
    glScalef(0.5,1.5,0.5);
    Quads();
    glPopMatrix();

    // RIGHT LEG
    glPushMatrix();
    glTranslatef(0.8,-1.7,0);
    glScalef(0.5,1.5,0.5);
    Quads();
    glPopMatrix();

    glPopMatrix();

    // =================================================
    // BIG CUBE
    // =================================================

    glPushMatrix();

    glTranslatef(2, -1, -12);

    glRotatef(cubeRot, 1,1,0);

    glScalef(2,2,2);

    Quads();

    glPopMatrix();

    // =================================================
    // SPHERE
    // =================================================

    glPushMatrix();

    glTranslatef(-2,-1,-10);

    glRotatef(sphereRot,0,1,0);

    glColor3f(1,1,1);

    glutWireSphere(1.5,30,30);

    glPopMatrix();

    // =================================================
    // CYLINDER
    // =================================================

    glPushMatrix();

    glTranslatef(5,-1,-14);

    glRotatef(cylinderRot,1,0,0);

    glColor3f(0.8,0.8,0.8);

    GLUquadric *cylinder;

    cylinder = gluNewQuadric();

    gluQuadricDrawStyle(cylinder, GLU_LINE);

    gluCylinder(cylinder,0.8,0.8,2.5,30,30);

    gluDeleteQuadric(cylinder);

    glPopMatrix();

    // =================================================
    // ROTATING TORUS (NOT FAN)
    // =================================================

    glPushMatrix();

    glTranslatef(0,3,-12);

    glRotatef(orbitRotate,1,1,0);

    glColor3f(1,1,0);

    glutWireTorus(0.4,1.2,30,30);

    glPopMatrix();

    glutSwapBuffers();
}

// ================= KEYBOARD =================

static void key(unsigned char key, int x, int y)
{
    switch(key)
    {
        case 27:
        case 'q':
            exit(0);
            break;

        // ================= ROBOT ROTATION =================

        case 'a': degreeX += 5; break;
        case 'b': degreeX -= 5; break;

        case 'c': degreeY += 5; break;
        case 'd': degreeY -= 5; break;

        case 'e': degreeZ += 5; break;
        case 'f': degreeZ -= 5; break;

        // ================= ROBOT MOVE =================

        case 'j': transX -= 0.5; break;
        case 'l': transX += 0.5; break;

        case 'i': transY += 0.5; break;
        case 'k': transY -= 0.5; break;

        case 'u': transZ += 0.5; break;
        case 'o': transZ -= 0.5; break;

        // ================= SCALE =================

        case '+': scale += 0.1; break;
        case '-': scale -= 0.1; break;

        // ================= CAMERA =================

        case 'w': camY -= 0.5; break;
        case 's': camY += 0.5; break;

        case 'A': camX += 0.5; break;
        case 'D': camX -= 0.5; break;

        case 'z': camZ += 0.5; break;
        case 'x': camZ -= 0.5; break;

        // ================= OBJECT ROTATION =================

        // Cube
        case '1': cubeRot += 5; break;
        case '2': cubeRot -= 5; break;

        // Sphere
        case '3': sphereRot += 5; break;
        case '4': sphereRot -= 5; break;

        // Cylinder
        case '5': cylinderRot += 5; break;
        case '6': cylinderRot -= 5; break;
    }

    glutPostRedisplay();
}

// ================= IDLE =================

static void idle(void)
{
    orbitRotate += 0.5;

    if(orbitRotate > 360)
        orbitRotate = 0;

    glutPostRedisplay();
}

// ================= MAIN =================

int main(int argc, char *argv[])
{
    glutInit(&argc, argv);

    glutInitWindowSize(1000,700);
    glutInitWindowPosition(50,50);

    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);

    glutCreateWindow("ID_2023000000076");

    glutReshapeFunc(resize);
    glutDisplayFunc(display);
    glutKeyboardFunc(key);
    glutIdleFunc(idle);

    glClearColor(0,0,0,1);

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);

    glutMainLoop();

    return EXIT_SUCCESS;
}
