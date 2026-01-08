#include <GL/glut. h>
#include <match.h>

float objects = 10.0;
float PI = 3.146;
float radius = 40.0;
float rotationAngle = 0.0;
float rotation = 0.0 ;
float aspect;

void reshape(int w, int h)
{
	if (h == 0)
		h = 1;
	aspect = (float)w / (float)h;
	
	glViewport(0,0, w,h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(45.0, aspect, 1.0, 200.0);
	gluLookAt(0.0, 20.0, 70.0, 0.0, -10.0, 0.0, 0.0, 1.0, 0.0);
	
	
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

void keyboard(undigned)
