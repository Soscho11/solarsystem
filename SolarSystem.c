
#include <GL/glut.h>
#include <math.h>
#include <stdlib.h>

#define PI 3.14159265

float angle[8] = {0};

float speed = 1.0;
float zoom = 35.0;

int pauseAnimation = 0;
int showOrbit = 1;

float distance[8] = {
    4, 6, 8, 11, 15, 19, 23, 27
};

float size[8] = {
    0.35, 0.55, 0.65, 0.48,
    1.3, 1.1, 0.9, 0.85
};

float color[8][3] = {
    {0.6, 0.6, 0.6},
    {1.0, 0.7, 0.2},
    {0.1, 0.3, 1.0},
    {1.0, 0.2, 0.1},
    {0.9, 0.6, 0.2},
    {0.8, 0.7, 0.5},
    {0.3, 0.8, 0.8},
    {0.2, 0.3, 0.9}
};

// Draw Orbit
void drawOrbit(float radius)
{
    glBegin(GL_LINE_LOOP);

    glColor3f(0.4, 0.4, 0.4);

    for(int i = 0; i < 360; i++)
    {
        float a = i * PI / 180;

        glVertex3f(
            radius * cos(a),
            0,
            radius * sin(a)
        );
    }

    glEnd();
}

// Draw Sun
void drawSun()
{
    glDisable(GL_LIGHTING);

    glColor3f(1.0, 0.5, 0.0);

    glutSolidSphere(2.0, 50, 50);

    glEnable(GL_LIGHTING);
}

// Draw Saturn Ring
void drawSaturnRing()
{
    glDisable(GL_LIGHTING);

    glColor3f(0.9, 0.7, 0.4);

    glBegin(GL_LINE_LOOP);

    for(int i = 0; i < 360; i++)
    {
        float a = i * PI / 180;

        glVertex3f(
            0,
            1.7 * cos(a),
            1.7 * sin(a)
        );
    }

    glEnd();

    glEnable(GL_LIGHTING);
}

// Draw Planets
void drawPlanets()
{
    int i;

    for(i = 0; i < 8; i++)
    {
        glPushMatrix();

        // Revolution
        glRotatef(angle[i], 0, 1, 0);

        glTranslatef(distance[i], 0, 0);

        // Rotation
        glRotatef(angle[i] * 2, 0, 1, 0);

        glColor3f(
            color[i][0],
            color[i][1],
            color[i][2]
        );

        glutSolidSphere(size[i], 30, 30);

        // Saturn Ring
        if(i == 5)
        {
            drawSaturnRing();
        }

        glPopMatrix();
    }
}

// Display Function
void display()
{
    int i;

    glClear(
        GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT
    );

    glLoadIdentity();

    gluLookAt(
        0, 18, zoom,
        0, 0, 0,
        0, 1, 0
    );

    // Draw Sun
    drawSun();

    // Draw Orbits
    if(showOrbit)
    {
        glDisable(GL_LIGHTING);

        for(i = 0; i < 8; i++)
        {
            drawOrbit(distance[i]);
        }

        glEnable(GL_LIGHTING);
    }

    // Draw Planets
    drawPlanets();

    glutSwapBuffers();
}

// Animation
void update(int value)
{
    int i;

    if(!pauseAnimation)
    {
        for(i = 0; i < 8; i++)
        {
            angle[i] += (0.5 + i * 0.1) * speed;

            if(angle[i] >= 360)
                angle[i] -= 360;
        }
    }

    glutPostRedisplay();

    glutTimerFunc(16, update, 0);
}

// Keyboard Controls
void keyboard(unsigned char key, int x, int y)
{
    int i;

    switch(key)
    {
        case ' ':
            pauseAnimation = !pauseAnimation;
            break;

        case '+':
        case '=':
            speed += 0.2;
            break;

        case '-':
        case '_':
            if(speed > 0.2)
                speed -= 0.2;
            break;

        case 'o':
        case 'O':
            showOrbit = !showOrbit;
            break;

        case 'w':
        case 'W':
            if(zoom > 10)
                zoom -= 2;
            break;

        case 's':
        case 'S':
            zoom += 2;
            break;

        case 'r':
        case 'R':
            speed = 1.0;
            zoom = 35.0;
            pauseAnimation = 0;

            for(i = 0; i < 8; i++)
                angle[i] = 0;

            break;

        case 27:
            exit(0);
    }

    glutPostRedisplay();
}

// Reshape Function
void reshape(int w, int h)
{
    if(h == 0)
        h = 1;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);

    glLoadIdentity();

    gluPerspective(
        45,
        (float)w / h,
        1,
        100
    );

    glMatrixMode(GL_MODELVIEW);
}

// Main Function
int main(int argc, char **argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(
        GLUT_DOUBLE |
        GLUT_RGB |
        GLUT_DEPTH
    );

    glutInitWindowSize(1200, 800);

    glutCreateWindow(
        "3D Solar System Simulation"
    );

    glEnable(GL_DEPTH_TEST);

    glEnable(GL_LIGHTING);

    glEnable(GL_LIGHT0);

    glEnable(GL_COLOR_MATERIAL);

    glColorMaterial(
        GL_FRONT,
        GL_AMBIENT_AND_DIFFUSE
    );

    glEnable(GL_NORMALIZE);

    glClearColor(0.0, 0.0, 0.05, 1.0);

    glutDisplayFunc(display);

    glutReshapeFunc(reshape);

    glutKeyboardFunc(keyboard);

    glutTimerFunc(16, update, 0);

    glutMainLoop();

    return 0;
}
