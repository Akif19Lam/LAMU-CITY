

#include <GL/glut.h>
#include <bits/stdc++.h>
using namespace std;

float car1X = -150;
float car2X = 1050;
float cloudX = 0;
float wheelAngle = 0;

bool nightMode = false;
bool paused = false;

// Draw rectangle
void rectangle(float x1, float y1, float x2, float y2)
{
    glBegin(GL_QUADS);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);
    glEnd();
}

// Draw circle
void circle(float x, float y, float radius)
{
    glBegin(GL_POLYGON);

    for(int i = 0; i < 360; i++)
    {
        float angle = i * 3.14159 / 180;

        glVertex2f(
            x + cos(angle) * radius,
            y + sin(angle) * radius
        );
    }

    glEnd();
}

// Draw wheel
void drawWheel(float x, float y)
{
    glColor3f(0.05, 0.05, 0.05);
    circle(x, y, 16);

    glColor3f(0.65, 0.65, 0.65);
    circle(x, y, 8);

    glPushMatrix();
    glTranslatef(x, y, 0);
    glRotatef(wheelAngle, 0, 0, 1);

    glColor3f(0.1, 0.1, 0.1);
    glLineWidth(2);

    glBegin(GL_LINES);
    glVertex2f(-7, 0);
    glVertex2f(7, 0);
    glVertex2f(0, -7);
    glVertex2f(0, 7);
    glVertex2f(-5, -5);
    glVertex2f(5, 5);
    glVertex2f(-5, 5);
    glVertex2f(5, -5);
    glEnd();

    glPopMatrix();
}

// Draw car
void drawCar(float x, float y, float r, float g, float b)
{
    glPushMatrix();
    glTranslatef(x, y, 0);

    // Body
    glColor3f(r, g, b);
    rectangle(0, 15, 120, 48);

    // Roof
    glBegin(GL_POLYGON);
    glVertex2f(25, 48);
    glVertex2f(43, 78);
    glVertex2f(85, 78);
    glVertex2f(105, 48);
    glEnd();

    // Windows
    glColor3f(0.65, 0.85, 1.0);

    glBegin(GL_QUADS);
    glVertex2f(48, 53);
    glVertex2f(48, 72);
    glVertex2f(62, 72);
    glVertex2f(62, 53);

    glVertex2f(67, 53);
    glVertex2f(67, 72);
    glVertex2f(82, 72);
    glVertex2f(92, 53);
    glEnd();

    // Headlight
    glColor3f(1, 1, 0.4);
    rectangle(115, 30, 122, 40);

    // Wheels
    drawWheel(28, 15);
    drawWheel(95, 15);

    glPopMatrix();
}

// Draw clouds
void drawCloud(float x, float y)
{
    glPushMatrix();
    glTranslatef(x, y, 0);

    glColor3f(0.95, 0.95, 0.95);

    circle(0, 0, 23);
    circle(25, 10, 28);
    circle(52, 0, 22);
    circle(25, -8, 23);

    glPopMatrix();
}

// Draw building
void drawBuilding(float x, float width, float height,
                  float r, float g, float b)
{
    glColor3f(r, g, b);
    rectangle(x, 220, x + width, 220 + height);

    // Roof
    glColor3f(r * 0.7, g * 0.7, b * 0.7);
    rectangle(x - 5, 220 + height,
              x + width + 5, 230 + height);

    // Windows
    for(float wx = x + 15; wx < x + width - 10; wx += 35)
    {
        for(float wy = 245; wy < 220 + height - 20; wy += 45)
        {
            if(nightMode)
                glColor3f(1.0, 0.85, 0.25);
            else
                glColor3f(0.55, 0.8, 1.0);

            rectangle(wx, wy, wx + 19, wy + 27);
        }
    }

    // Door
    glColor3f(0.15, 0.12, 0.1);
    rectangle(x + width / 2 - 13, 220,
              x + width / 2 + 13, 260);
}

// Draw tree
void drawTree(float x, float y)
{
    glColor3f(0.35, 0.18, 0.08);
    rectangle(x - 7, y, x + 7, y + 45);

    glColor3f(0.05, 0.5, 0.15);
    circle(x, y + 55, 25);
    circle(x - 17, y + 43, 19);
    circle(x + 17, y + 43, 19);
}

// Draw streetlight
void drawStreetLight(float x)
{
    glColor3f(0.2, 0.2, 0.2);

    rectangle(x, 190, x + 6, 310);
    rectangle(x - 18, 305, x + 30, 312);

    if(nightMode)
        glColor3f(1.0, 0.95, 0.3);
    else
        glColor3f(0.9, 0.9, 0.7);

    circle(x + 30, 305, 9);
}

// Draw background
void drawBackground()
{
    if(nightMode)
        glColor3f(0.025, 0.04, 0.16);
    else
        glColor3f(0.35, 0.72, 0.95);

    rectangle(0, 220, 1000, 700);

    // Sun / Moon
    if(nightMode)
    {
        glColor3f(0.95, 0.95, 0.8);
        circle(850, 590, 38);
    }
    else
    {
        glColor3f(1.0, 0.85, 0.1);
        circle(850, 590, 45);
    }

    // Clouds
    if(!nightMode)
    {
        drawCloud(150 + cloudX, 580);
        drawCloud(430 + cloudX, 620);
        drawCloud(700 + cloudX, 540);
    }

    // Buildings
    drawBuilding(20, 120, 220, 0.65, 0.3, 0.35);
    drawBuilding(160, 140, 310, 0.3, 0.35, 0.65);
    drawBuilding(320, 115, 250, 0.55, 0.4, 0.25);
    drawBuilding(455, 150, 350, 0.25, 0.4, 0.5);
    drawBuilding(625, 120, 270, 0.5, 0.3, 0.55);
    drawBuilding(765, 140, 320, 0.25, 0.45, 0.35);
    drawBuilding(920, 100, 230, 0.6, 0.35, 0.25);
}

// Draw road
void drawRoad()
{
    // Grass
    glColor3f(0.15, 0.48, 0.17);
    rectangle(0, 0, 1000, 220);

    // Sidewalk
    glColor3f(0.65, 0.65, 0.65);
    rectangle(0, 190, 1000, 220);

    // Road
    glColor3f(0.16, 0.16, 0.18);
    rectangle(0, 60, 1000, 190);

    // Road markings
    glColor3f(1, 1, 1);

    for(int x = 0; x < 1000; x += 100)
        rectangle(x, 120, x + 55, 124);

    // Road edges
    glColor3f(1, 0.85, 0.1);
    rectangle(0, 65, 1000, 69);
    rectangle(0, 185, 1000, 189);
}

// Draw entire city
void drawCity()
{
    drawBackground();
    drawRoad();

    // Trees
    drawTree(100, 220);
    drawTree(280, 220);
    drawTree(580, 220);
    drawTree(900, 220);

    // Streetlights
    drawStreetLight(390);
    drawStreetLight(690);

    // Cars
    drawCar(car1X, 135, 0.9, 0.05, 0.05);
    drawCar(car2X, 75, 0.05, 0.2, 0.9);
}

// Display
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    drawCity();

    glutSwapBuffers();
}

// Animation
void update(int value)
{
    if(!paused)
    {
        car1X += 4;
        car2X -= 4;

        cloudX += 0.5;
        wheelAngle -= 10;

        if(car1X > 1100)
            car1X = -150;

        if(car2X < -150)
            car2X = 1100;

        if(cloudX > 1100)
            cloudX = -500;
    }

    glutPostRedisplay();
    glutTimerFunc(30, update, 0);
}

// Keyboard
void keyboard(unsigned char key, int x, int y)
{
    if(key == 'n' || key == 'N')
        nightMode = true;

    if(key == 'd' || key == 'D')
        nightMode = false;

    if(key == ' ')
        paused = !paused;

    if(key == 'r' || key == 'R')
    {
        car1X = -150;
        car2X = 1050;
        cloudX = 0;
    }

    if(key == 27)
        exit(0);

    glutPostRedisplay();
}

// Main
int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(1000, 700);
    glutInitWindowPosition(100, 50);

    glutCreateWindow("NEON CITY - Smart City Simulator");

    glClearColor(0, 0, 0, 1);

    gluOrtho2D(0, 1000, 0, 700);

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(30, update, 0);

    glutMainLoop();

    return 0;
}
