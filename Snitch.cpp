#include <windows.h>
#include <glut.h>
#include <cmath>

#include "Snitch.h"
#include "Game.h"

extern bool lightingEnabled;

// Rendering must not advance the simulation.
void drawGoldenSnitch() {
    glPushMatrix();

    glTranslatef(snitchX, 3.5f, snitchZ);
    glRotatef(currentSnitchAngle, 0.0f, 1.0f, 0.0f);

    float time = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
    glRotatef(sin(time * 15.0f) * 15.0f, 1.0f, 0.0f, 0.0f);
    glRotatef(cos(time * 20.0f) * 15.0f, 0.0f, 0.0f, 1.0f);

    glDisable(GL_TEXTURE_2D);

    //  THE GOLD BODY
    if (lightingEnabled) {
        GLfloat goldAmbient[] = { 0.24725f, 0.1995f, 0.0745f, 1.0f };
        GLfloat goldDiffuse[] = { 0.75164f, 0.60648f, 0.22648f, 1.0f };
        GLfloat goldSpecular[] = { 0.62828f, 0.5558f, 0.366065f, 1.0f };
        glMaterialfv(GL_FRONT, GL_AMBIENT, goldAmbient);
        glMaterialfv(GL_FRONT, GL_DIFFUSE, goldDiffuse);
        glMaterialfv(GL_FRONT, GL_SPECULAR, goldSpecular);
        glMaterialf(GL_FRONT, GL_SHININESS, 50.0f);
    }
    glColor3f(1.0f, 0.84f, 0.0f);
    glutSolidSphere(0.4f, 16, 16);

    //  THE SILVER WINGS
    float wingAngle = sin(time * 100.0f) * 45.0f;

    if (lightingEnabled) {
        GLfloat silver[] = { 0.8f, 0.8f, 0.8f, 1.0f };
        glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, silver);
        GLfloat lowSpecular[] = { 0.2f, 0.2f, 0.2f, 1.0f };
        glMaterialfv(GL_FRONT, GL_SPECULAR, lowSpecular);
    }
    glColor3f(0.9f, 0.9f, 0.9f);

    // Left Wing
    glPushMatrix();
    glTranslatef(-0.3f, 0.0f, 0.0f);
    glRotatef(-wingAngle, 0.0f, 0.0f, 1.0f);
    glTranslatef(-0.8f, 0.0f, 0.0f);
    glScalef(1.5f, 0.05f, 0.3f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Right Wing
    glPushMatrix();
    glTranslatef(0.3f, 0.0f, 0.0f);
    glRotatef(wingAngle, 0.0f, 0.0f, 1.0f);
    glTranslatef(0.8f, 0.0f, 0.0f);
    glScalef(1.5f, 0.05f, 0.3f);
    glutSolidCube(1.0f);
    glPopMatrix();

    //  CLEANUP MATERIALS
    if (lightingEnabled) {
        GLfloat defaultAmbient[] = { 0.2f, 0.2f, 0.2f, 1.0f };
        GLfloat defaultDiffuse[] = { 0.8f, 0.8f, 0.8f, 1.0f };
        GLfloat defaultSpecular[] = { 0.0f, 0.0f, 0.0f, 1.0f };
        glMaterialfv(GL_FRONT, GL_AMBIENT, defaultAmbient);
        glMaterialfv(GL_FRONT, GL_DIFFUSE, defaultDiffuse);
        glMaterialfv(GL_FRONT, GL_SPECULAR, defaultSpecular);
        glMaterialf(GL_FRONT, GL_SHININESS, 0.0f);
    }

    glColor3f(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}