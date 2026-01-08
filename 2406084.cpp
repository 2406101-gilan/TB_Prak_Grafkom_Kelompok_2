#include <GL/glut.h>
#include <math.h>

struct Object
{
    struct LocalArea
    {
        bool movingUp[1] = {true};
        float yOffset[1] = {true};

    } local;

    float angle = 0.0;
    float speed = 0.0001;
    float radius = 60.0;
    float rotating = 0.0;

    float camPosX, camPosZ;
    float camPosY = 35.0;

    bool isMove[2] = {true, true};
    bool hidden = true;

    void cartesius(float r, float g, float b)
    {
        glLineWidth(2.0);
        glColor3ub(r, g, b);
        glBegin(GL_LINE_LOOP);

        glVertex3f(-200.0, 0.0, 0.0);
        glVertex3f(200.0, 0.0, 0.0);

        glVertex3f(0.0, -200.0, 0.0);
        glVertex3f(0.0, 200.0, 0.0);

        glVertex3f(0.0, 0.0, -200.0);
        glVertex3f(0.0, 0.0, 200.0);
        glEnd();
    }

    void snake(float r, float g, float b)
    {
        float x = 0.0;
        glLineWidth(2.0);

        glPushMatrix();
        glTranslated(0, local.yOffset[0], 0);

        glBegin(GL_LINE_STRIP);
        for (x = -8.0; x <= 6.28 * 1.5; x += 0.15)
        {
            glColor3ub(r, g, b);
            glVertex3f(0.3 * sin(x + rotating), x, 0.3 * cos(x + rotating));
        }
        glEnd();

        glPopMatrix();

        if (local.movingUp[0])
        {
            local.yOffset[0] += 0.001;
            if (local.yOffset[0] >= 35.0f)
            {
                local.movingUp[0] = false;
            }
        }
        else
        {
            local.yOffset[0] -= 0.001;
            if (local.yOffset[0] <= -80.0f)
            {
                local.movingUp[0] = true;
            }
        }

        if (isMove[0])
        {
            rotating += 0.0005;
        }
    }

} draw, pos, looping;

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    /*
    ========================================================================================================
    */

    // cam
    pos.camPosX = pos.radius * cos(looping.angle);
    pos.camPosZ = pos.radius * sin(looping.angle);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, 1.0, 1.0, 150.0);
    gluLookAt(pos.camPosX, pos.camPosY, pos.camPosZ, 0.0, -10.0, 0.0, 0.0, 1.0, 0.0);
    glMatrixMode(GL_MODELVIEW);

    /*
    ========================================================================================================
    */

    // Show
    if (draw.hidden)
    {
        draw.cartesius(23, 107, 135);
    }
    draw.snake(218, 255, 251);

    /*
    ========================================================================================================
    */

    if (looping.isMove[1])
    {
        looping.angle += looping.speed;
        if (looping.angle > 2 * 3.14)
        {
            looping.angle -= 2 * 3.14;
        }
    }

    glFlush();
    glutSwapBuffers();
    glutPostRedisplay();
}

void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 27:
        exit(0);
        break;
    case 'h':
        draw.hidden = !draw.hidden;
        break;
    case 'c':
        looping.isMove[1] = !looping.isMove[1];
        break;
    }
    glutPostRedisplay();
}

void myinit(const char *judul)
{
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);
    glutCreateWindow(judul);
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.0 / 255.0, 28.0 / 255.0, 48.0 / 255.0, 1.0);
}

int main(int argc, char *argv[])
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB | GLUT_DEPTH);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    myinit("Code 01");
    glutMainLoop();
    return 0;
}
