//Aslan Mammdadov 22401068 Section:002


//Additional feature: Amount of missed mines are displayed on the screen and updated

#define _CRT_SECURE_NO_WARNINGS
#define MINE_RADIUS 28  // for collission dtection
#define ROCKET_RADIUS 3
#include <GL/glut.h>
#define GL_SILENCE_DEPRECATION
#ifdef _MSC_VER
#endif
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <math.h>
#include <string.h>


#define WINDOW_WIDTH  860
#define WINDOW_HEIGHT 750
#define PI 3.1415
#define D2R 0.0174532
int mineX[5];
int mineRandomY[5];
int attempt = 0;
int RocketY = 0;
int rocketMovement;
double rocketX = 0;
int rocketLeft = 0;
int rocketRight = 0;
double moveR = 0;
double moveL = 0;
int missedCount = 0;
double timer = 30;
bool timerOnOff = 1;
int minecount = 0;
int onAir = 0;

void vprint2(int x, int y, float size, const char* string, ...) {
    va_list ap;
    va_start(ap, string);
    char str[1024];
    vsprintf(str, string, ap);
    va_end(ap);
    glPushMatrix();
    glTranslatef(x, y, 0);
    glScalef(size, size, 1);

    int len, i;
    len = (int)strlen(str);
    for (i = 0; i < len; i++)
        glutStrokeCharacter(GLUT_STROKE_ROMAN, str[i]);
    glPopMatrix();
}


void circle(double x, double y, double r) {
    float angle;
    glBegin(GL_POLYGON);
    for (int i = 0; i < 100; i++)
    {
        angle = 2 * PI * i / 100;
        glVertex2f(x + r * cos(angle), y + r * sin(angle));
    }
    glEnd();
}


void vprint(int x, int y, void* font, const char* string, ...) {
    va_list ap;
    va_start(ap, string);
    char str[1024];
    vsprintf(str, string, ap);
    va_end(ap);

    int len, i;
    glRasterPos2f(x, y);
    len = (int)strlen(str);
    for (i = 0; i < len; i++)
        glutBitmapCharacter(font, str[i]);
}

void checkCollisionAndReset() {

    double rocket = -31 + rocketX;
    double ballY = -250 + RocketY;

    for (int i = 0; i < 5; i++) {
        double meteorX = mineX[i];
        double meteorY = 205 + mineRandomY[i];

        // collision detection 
        double rocketDist = sqrt(pow(rocket - meteorX, 2) + pow(ballY - meteorY, 2));
        if (rocketDist < (MINE_RADIUS + ROCKET_RADIUS)) {
            // respawning the mine 
            mineX[i] = 500 + (rand() % 800);
            mineRandomY[i] = 0 - (rand() % 250);
            minecount++;
        }
    }
}


void onKeyDown(unsigned char key, int x, int y) {
    if (key == ' ') {
        rocketMovement = 15;  // missle speed
    }
}

void onTimer(int v) {
    if (timerOnOff) {

        if (timer <= 0.00) {
            timerOnOff = !timerOnOff;

        }
        else {
            timer -= 0.01;
        }
        if (RocketY > 500) {

            rocketMovement = 0;
            RocketY -= 510;

            rocketX += onAir;
            onAir = 0;
        }
        else {
            RocketY += rocketMovement;
        }
        if (rocketMovement == 0) {
            if (rocketLeft + rocketRight < 400) {
                rocketX += moveR;

            }
            if (rocketLeft + rocketRight > -250) {
                rocketX += moveL;
            }

        }
        else {
            if (rocketLeft + rocketRight < 400 && moveR > 0) {
                onAir += moveR;
            }
            if (rocketLeft + rocketRight > -250 && moveL < 0) {
                onAir += moveL;
            }
        }


        for (int i = 0; i < 5; i++) {
            mineX[i] -= 1;
            if (mineX[i] < -255) {
                missedCount++;
                mineX[i] = 500 + (rand() % 800);
                mineRandomY[i] = -(rand() % 250);
            }
        }


        mineX[0] -= 1;
        mineX[1] -= 1;
        mineX[2] -= 1;
        mineX[3] -= 1;
        mineX[4] -= 1;
        if (rocketLeft + rocketRight < 400) {
            rocketLeft += moveR;

        }
        if (rocketLeft + rocketRight > -250) {
            rocketRight += moveL;
        }

        checkCollisionAndReset();

        glutPostRedisplay();
    }
    glutTimerFunc(10, onTimer, v);
}

void onResize(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-w / 2, w / 2, -h / 2, h / 2, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void onSpecialKeyDown(int key, int x, int y) {
    if (key == GLUT_KEY_RIGHT) {
        moveR = 3;
    }
    if (key == GLUT_KEY_LEFT) {
        moveL = -3;

    }
    if (key == GLUT_KEY_F1) {
        timerOnOff = !timerOnOff;
        attempt++;
        if (timer <= 0.2) {
            mineRandomY[0] = 0 - (rand() % 350);
            mineRandomY[1] = 0 - (rand() % 350);
            mineRandomY[2] = 0 - (rand() % 350);
            mineRandomY[3] = 0 - (rand() % 350);
            mineRandomY[4] = 0 - (rand() % 350);
            mineX[0] = 500 - (rand() % 860);
            mineX[1] = 500 - (rand() % 860);
            mineX[2] = 500 - (rand() % 860);
            mineX[3] = 500 - (rand() % 860);
            mineX[4] = 500 - (rand() % 860);
            missedCount = 0;
            minecount = 0;
            timer = 30.0;
        }
    }

}

void onSpecialKeyUp(int key, int x, int y) {
    if (key == GLUT_KEY_RIGHT) {
        moveR = 0;
    }
    if (key == GLUT_KEY_LEFT) {
        moveL = 0;
    }
}

void submarine() {


    glColor3ub(100, 100, 100);

    glBegin(GL_QUADS); //front wings
    glVertex2f(-20 + rocketLeft + rocketRight, -213);
    glVertex2f(20 + rocketLeft + rocketRight, -213);
    glVertex2f(20 + rocketLeft + rocketRight, -222);
    glVertex2f(-20 + rocketLeft + rocketRight, -222);
    glEnd();


    glColor3ub(95, 95, 95);

    glBegin(GL_QUADS); //midle rocket holder
    glVertex2f(-18 + rocketLeft + rocketRight, -240);
    glVertex2f(18 + rocketLeft + rocketRight, -240);
    glVertex2f(18 + rocketLeft + rocketRight, -265);
    glVertex2f(-18 + rocketLeft + rocketRight, -265);
    glEnd();

    glColor3ub(80, 80, 80);

    glBegin(GL_QUADS); //side rocket holder
    glVertex2f(-27 + rocketLeft + rocketRight, -250);
    glVertex2f(-18 + rocketLeft + rocketRight, -244);
    glVertex2f(-18 + rocketLeft + rocketRight, -262);
    glVertex2f(-27 + rocketLeft + rocketRight, -262);
    glEnd();



    // back wings
    glBegin(GL_POLYGON);
    glVertex2f(10 + rocketLeft + rocketRight, -343);
    glVertex2f(-10 + rocketLeft + rocketRight, -343);
    glVertex2f(-6 + rocketLeft + rocketRight, -335);
    glVertex2f(6 + rocketLeft + rocketRight, -335);
    glEnd();


    glBegin(GL_POLYGON);
    glVertex2f(3 + rocketLeft + rocketRight, -340);
    glVertex2f(-3 + rocketLeft + rocketRight, -340);
    glVertex2f(-6 + rocketLeft + rocketRight, -347);
    glVertex2f(6 + rocketLeft + rocketRight, -347);
    glEnd();


    glColor3ub(120, 120, 120); //head
    circle(0 + rocketLeft + rocketRight, -200, 15);



    glBegin(GL_POLYGON); //tail
    glVertex2f(5 + rocketLeft + rocketRight, -335);
    glVertex2f(-5 + rocketLeft + rocketRight, -335);
    glVertex2f(-15 + rocketLeft + rocketRight, -300);
    glVertex2f(15 + rocketLeft + rocketRight, -300);
    glEnd();

    glBegin(GL_POLYGON); //body
    glVertex2f(-15 + rocketLeft + rocketRight, -200);
    glVertex2f(15 + rocketLeft + rocketRight, -200);
    glVertex2f(15 + rocketLeft + rocketRight, -300);
    glVertex2f(-15 + rocketLeft + rocketRight, -300);
    glEnd();

}

void mine() {
    glColor3f(0.75, 0.75, 0.75);



    circle(mineX[0], 205 + mineRandomY[0], MINE_RADIUS);
    glBegin(GL_POLYGON);
    glVertex2f(-3 + mineX[0], 240 + mineRandomY[0]);
    glVertex2f(3 + mineX[0], 240 + mineRandomY[0]);
    glVertex2f(3 + mineX[0], 170 + mineRandomY[0]);
    glVertex2f(-3 + mineX[0], 170 + mineRandomY[0]);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(-35 + mineX[0], 208 + mineRandomY[0]);
    glVertex2f(35 + mineX[0], 208 + mineRandomY[0]);
    glVertex2f(35 + mineX[0], 202 + mineRandomY[0]);
    glVertex2f(-35 + mineX[0], 202 + mineRandomY[0]);
    glEnd();

    circle(mineX[1], 205 + mineRandomY[1], MINE_RADIUS);
    glBegin(GL_POLYGON);
    glVertex2f(-3 + mineX[1], 240 + mineRandomY[1]);
    glVertex2f(3 + mineX[1], 240 + mineRandomY[1]);
    glVertex2f(3 + mineX[1], 170 + mineRandomY[1]);
    glVertex2f(-3 + mineX[1], 170 + mineRandomY[1]);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(-35 + mineX[1], 208 + mineRandomY[1]);
    glVertex2f(35 + mineX[1], 208 + mineRandomY[1]);
    glVertex2f(35 + mineX[1], 202 + mineRandomY[1]);
    glVertex2f(-35 + mineX[1], 202 + mineRandomY[1]);
    glEnd();


    circle(mineX[2], 205 + mineRandomY[2], MINE_RADIUS);
    glBegin(GL_POLYGON);
    glVertex2f(-3 + mineX[2], 240 + mineRandomY[2]);
    glVertex2f(3 + mineX[2], 240 + mineRandomY[2]);
    glVertex2f(3 + mineX[2], 170 + mineRandomY[2]);
    glVertex2f(-3 + mineX[2], 170 + mineRandomY[2]);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(-35 + mineX[2], 208 + mineRandomY[2]);
    glVertex2f(35 + mineX[2], 208 + mineRandomY[2]);
    glVertex2f(35 + mineX[2], 202 + mineRandomY[2]);
    glVertex2f(-35 + mineX[2], 202 + mineRandomY[2]);
    glEnd();

    circle(mineX[3], 205 + mineRandomY[3], MINE_RADIUS);
    glBegin(GL_POLYGON);
    glVertex2f(-3 + mineX[3], 240 + mineRandomY[3]);
    glVertex2f(3 + mineX[3], 240 + mineRandomY[3]);
    glVertex2f(3 + mineX[3], 170 + mineRandomY[3]);
    glVertex2f(-3 + mineX[3], 170 + mineRandomY[3]);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(-35 + mineX[3], 208 + mineRandomY[3]);
    glVertex2f(35 + mineX[3], 208 + mineRandomY[3]);
    glVertex2f(35 + mineX[3], 202 + mineRandomY[3]);
    glVertex2f(-35 + mineX[3], 202 + mineRandomY[3]);
    glEnd();

    circle(mineX[4], 205 + mineRandomY[4], MINE_RADIUS);
    glBegin(GL_POLYGON);
    glVertex2f(-3 + mineX[4], 240 + mineRandomY[4]);
    glVertex2f(3 + mineX[4], 240 + mineRandomY[4]);
    glVertex2f(3 + mineX[4], 170 + mineRandomY[4]);
    glVertex2f(-3 + mineX[4], 170 + mineRandomY[4]);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(-35 + mineX[4], 208 + mineRandomY[4]);
    glVertex2f(35 + mineX[4], 208 + mineRandomY[4]);
    glVertex2f(35 + mineX[4], 202 + mineRandomY[4]);
    glVertex2f(-35 + mineX[4], 202 + mineRandomY[4]);
    glEnd();
}
void drawRocket(double x, double y, double size) {
    glPushMatrix();
    glTranslatef(x, y, 0);
    glScalef(size, size, 1);

    //body
    glColor3f(0.5, 0, 0);
    glBegin(GL_QUADS);
    glVertex2f(0, -8); //bottom left
    glVertex2f(5, -8); //bottom right
    glVertex2f(5, 5);  //top right
    glVertex2f(0, 5);  //top left
    glEnd();


    glPopMatrix();
}


void display() {

    glClear(GL_COLOR_BUFFER_BIT);
    glBegin(GL_QUADS);
    glColor3f(0.1, 0.1, 0.4);  //background color
    glVertex2f(800, 600);
    glVertex2f(-800, 600);
    glColor3f(0, 0, 0.3);
    glVertex2f(-800, -600);
    glVertex2f(800, -600);

    glEnd();
    glBegin(GL_QUADS);
    glColor3f(0, 0, 0);
    glVertex2f(-280, 380);
    glVertex2f(-430, 380);
    glVertex2f(-430, -380);
    glVertex2f(-280, -380);

    glEnd();
    glColor3ub(200, 0, 0);
    vprint2(-410, 300, 0.20, "TIME:");
    vprint2(-410, 270, 0.20, "%.2f", timer);
    glColor3f(1.0, 1.0, 1.0);
    drawRocket(-30 + rocketX, -250 + RocketY, 2);
    submarine();
    if (!timerOnOff && attempt == 0) {
        glColor3ub(255, 255, 255);
        vprint2(-100, 0, 0.20, "Press F1 to start");
    }
    else {
        glColor3ub(255, 255, 255);
        vprint2(-420, 200, 0.2, "Fire:");
        vprint2(-420, 170, 0.2, "Spacebar");
        vprint2(-420, 100, 0.2, "Pause: F1");
        vprint2(-420, 40, 0.2, "Left/Right:");
        vprint2(-420, 10, 0.17, "Arrow Keys");
    }


    vprint2(-420, -300, 0.20, "Score: %d", minecount);
    glColor3ub(200, 0, 0);
    vprint2(-420, -270, 0.20, "Missed: %d", missedCount);


    mine();

    glutSwapBuffers();
}



int main(int argc, char* argv[]) {
    mineRandomY[0] = 0 - (rand() % 250);
    mineRandomY[1] = 0 - (rand() % 250);
    mineRandomY[2] = 0 - (rand() % 250);
    mineRandomY[3] = 0 - (rand() % 250);
    mineRandomY[4] = 0 - (rand() % 250);
    mineX[0] = 500 + (rand() % 800);
    mineX[1] = 500 + (rand() % 800);
    mineX[2] = 500 + (rand() % 800);
    mineX[3] = 500 + (rand() % 800);
    mineX[4] = 500 + (rand() % 800);
    timerOnOff = !timerOnOff;

    glutInit(&argc, argv);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutInitWindowPosition(400, 0);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE);
    glutCreateWindow("Submarine defence. Aslan Mammadov");


    glutDisplayFunc(display);
    glutReshapeFunc(onResize);
    glutKeyboardFunc(onKeyDown);
    glutSpecialFunc(onSpecialKeyDown);
    glutSpecialUpFunc(onSpecialKeyUp);
    glutTimerFunc(10, onTimer, 1);

    glutMainLoop();

    return 0;
}