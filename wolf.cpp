#include <GL/glut.h>
#include <cmath>

// Wolf animation variables
float wolfX = -3.0f;
bool walkingRight = true;
float mouthAngle = 0.0f;
bool mouthOpening = true;

void drawWolf() {
    glPushMatrix();

    // Body
    glColor3f(0.2f, 0.2f, 0.2f);
    glPushMatrix();
    glScalef(1.5f, 0.5f, 0.5f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Head
    glPushMatrix();
    glTranslatef(0.9f, 0.2f, 0.0f);
    glScalef(0.5f, 0.4f, 0.4f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Snout
    glColor3f(0.1f, 0.1f, 0.1f);
    glPushMatrix();
    glTranslatef(1.2f, 0.1f, 0.0f);
    glScalef(0.3f, 0.2f, 0.2f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Mouth (animated open/close)
    glPushMatrix();
    glTranslatef(1.2f, -0.05f, 0.0f);
    glRotatef(mouthAngle, 1, 0, 0);
    glColor3f(0.1f, 0.05f, 0.05f);
    glTranslatef(0.0f, -0.1f, 0.0f);
    glScalef(0.3f, 0.1f, 0.2f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Eyes
    glColor3f(1.0f, 0.0f, 0.0f);
    glPushMatrix();
    glTranslatef(1.0f, 0.25f, 0.15f);
    glutSolidSphere(0.05, 10, 10);
    glTranslatef(0.0f, 0.0f, -0.3f);
    glutSolidSphere(0.05, 10, 10);
    glPopMatrix();

    // Ears
    glColor3f(0.1f, 0.1f, 0.1f);
    glPushMatrix();
    glTranslatef(0.85f, 0.45f, 0.2f);
    glutSolidCone(0.1, 0.2, 10, 2);
    glTranslatef(0.0f, 0.0f, -0.4f);
    glutSolidCone(0.1, 0.2, 10, 2);
    glPopMatrix();

    // Legs
    glColor3f(0.15f, 0.15f, 0.15f);
    for (float z = -0.3f; z <= 0.3f; z += 0.6f) {
        // Front legs
        glPushMatrix();
        glTranslatef(0.5f, -0.4f, z);
        glScalef(0.1f, 0.5f, 0.1f);
        glutSolidCube(1.0);
        glPopMatrix();

        // Back legs
        glPushMatrix();
        glTranslatef(-0.5f, -0.3f, z);
        glRotatef(-20, 1, 0, 0);
        glScalef(0.15f, 0.5f, 0.1f);
        glutSolidCube(1.0);
        glPopMatrix();
    }

    // Tail
    glColor3f(0.2f, 0.2f, 0.2f);
    glPushMatrix();
    glTranslatef(-0.9f, 0.0f, 0.0f);
    glRotatef(30, 0, 0, 1);
    glScalef(0.1f, 0.4f, 0.1f);
    glutSolidCube(1.0);
    glPopMatrix();

    glPopMatrix();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    gluLookAt(0.0, 3.0, 8.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);

    // Ground
    glColor3f(0.3f, 0.8f, 0.3f);
    glBegin(GL_QUADS);
    glVertex3f(-10.0f, -0.5f, -10.0f);
    glVertex3f(10.0f, -0.5f, -10.0f);
    glVertex3f(10.0f, -0.5f, 10.0f);
    glVertex3f(-10.0f, -0.5f, 10.0f);
    glEnd();

    // Draw animated wolf
    glPushMatrix();
    glTranslatef(wolfX, 0.0f, 0.0f);
    drawWolf();
    glPopMatrix();

    glutSwapBuffers();
}

void timer(int value) {
    // Move wolf left and right
    if (walkingRight) {
        wolfX += 0.02f;
        if (wolfX > 3.0f) walkingRight = false;
    }
    else {
        wolfX -= 0.02f;
        if (wolfX < -3.0f) walkingRight = true;
    }

    // Animate mouth (open/close)
    if (mouthOpening) {
        mouthAngle += 1.5f;
        if (mouthAngle > 30.0f) mouthOpening = false;
    }
    else {
        mouthAngle -= 1.5f;
        if (mouthAngle < 5.0f) mouthOpening = true;
    }

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0); // ~60 FPS
}

void init() {
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.5f, 0.8f, 1.0f, 1.0f); // Sky blue
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Scary Wolf Animation");

    init();
    glutDisplayFunc(display);
    glutTimerFunc(0, timer, 0);
    glutMainLoop();
    return 0;
}
