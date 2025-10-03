#include <GL/glut.h>
#include <cmath>
#include <stdlib.h>
#include <time.h>
#include <iostream>

using namespace std;

// Ângulo de rotação dos planetas/luas
float anguloME , anguloV , anguloT, anguloM, anguloJ , anguloS, anguloU, anguloN , anguloP = 0.0;
float  a, b = 15, zz = -2.0;
//variaveis para criacao das estrelas
int verifica = 0;
float matrixX[20][20];
float matrixY[20][20];
float matrixZ[20][20];
char modo = 'g';
bool telacheia;

//funcao de criacao do traçado das orbitas dos planetas
void orbita(float raio) {
    float theta;
    glPushMatrix();
    glColor3ub(255, 255, 255);
    glRotatef(90, 1, 0, 0);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 360; i++) {
        theta = i * 3.1415 / 180;
        glVertex2f(raio * cos(theta), raio * sin(theta));
    }
    glEnd();
    glPopMatrix();
}

void DesenhaMercurio(float angulo) {
    glPushMatrix();
    orbita(0.2);
    glRotatef( angulo, 0.0, 1.0, 0.0); // Aplica a rotação da órbita
    glTranslatef( 0.2 , 0.0, 0.0); // Translada para a posição da esfera orbitante
    glColor3ub(193, 192, 192);
    glutSolidSphere(0.009, 50, 50); // Desenha a esfera orbitante
    glPopMatrix();

}

void DesenhaVenos(float angulo) {
    glPushMatrix();
    orbita(0.28);
    glRotatef(angulo, 0.0, 1.0, 0.0); // Aplica a rotação da órbita
    glTranslatef(0.28, 0.0, 0.0); // Translada para a posição da esfera orbitante
    glColor3ub(246, 205, 170);
    glutSolidSphere(0.04, 50, 50); // Desenha a esfera orbitante
    glPopMatrix();
}

void DesenhaTerra(float angulo) {
    glPushMatrix();
    orbita(0.39);
    glRotatef(angulo, 0.0, 1.0, 0.0); // Aplica a rotação da órbita
    glTranslatef(0.39, 0.0, 0.0); // Translada para a posição da esfera orbitante
    glColor3ub(33, 45, 96);
    glutSolidSphere(0.03, 50, 50); // Desenha a esfera orbitante
    glColor3ub(255 ,255 , 255.);
    glRotatef(angulo, 1.0, 1.0, 0.0); // Aplica a rotação da órbita
    glTranslatef(-0.03, 0.03, 0.0);
    glutSolidSphere(0.005, 50, 50);
    glPopMatrix();
}

void DesenhaMarte(float angulo) {
    glPushMatrix();
    orbita(0.47);
    glRotatef(angulo, 0.0, 1.0, 0.0); // Aplica a rotação da órbita
    glTranslatef(0.47, 0.0, 0.0); // Translada para a posição da esfera orbitante
    glColor3ub(242, 123, 95);
    glutSolidSphere(0.014, 50, 50); // Desenha a esfera orbitante
    glPopMatrix();
}

void DesenhaJupter(float angulo) {
    glPushMatrix();
    orbita(0.58);
    glRotatef(angulo, 0.0, 1.0, 0.0); // Aplica a rotação da órbita
    glTranslatef(0.58, 0.0, 0.0); // Translada para a posição da esfera orbitante
    glColor3ub(191, 175, 155);
    glutSolidSphere(0.07, 50, 50); // Desenha a esfera orbitante
    glPopMatrix();
}

void DesenhaSaturno(float angulo) {
    glPushMatrix();
    orbita(0.75);
    glRotatef(angulo, 0.0, 1.0, 0.0); // Aplica a rotação da órbita
    glTranslatef(0.75, 0.0, 0.0); // Translada para a posição da esfera orbitante
    glColor3ub(218, 183, 120);
    glutSolidSphere(0.055, 50, 50); // Desenha a esfera orbitante
    glRotatef(180, 0.0, 1.0, 1.0);
    glColor3ub(192, 164, 128);
    glutSolidTorus(0.01, 0.077, 32.0, 32.0);
    glPopMatrix();
}

void DesenhaUrano(float angulo) {
    glPushMatrix();
    orbita(0.88);
    glRotatef(angulo, 0.0, 1.0, 0.0); // Aplica a rotação da órbita
    glTranslatef(0.88, 0.0, 0.0); // Translada para a posição da esfera orbitante
    glColor3ub(208, 236, 240);
    glutSolidSphere(0.02, 50, 50); // Desenha a esfera orbitante
    glPopMatrix();
}

void DesenhaNeturno(float angulo) {
    glPushMatrix();
    orbita(0.94);
    glRotatef(angulo, 0.0, 1.0, 0.0); // Aplica a rotação da órbita
    glTranslatef(0.94, 0.0, 0.0); // Translada para a posição da esfera orbitante
    glColor3ub(119, 158, 191);
    glutSolidSphere(0.03, 50, 50); // Desenha a esfera orbitante
    glPopMatrix();
}

void DesenhaPlutao(float angulo) {
    glPushMatrix();
    orbita(0.99);
    glRotatef(angulo, 0.0, 1.0, 0.0); // Aplica a rotação da órbita
    glTranslatef(0.99, 0.0, 0.0); // Translada para a posição da esfera orbitante
    glColor3ub(207, 173, 142);
    glutSolidSphere(0.005, 50, 50); // Desenha a esfera orbitante
    glPopMatrix();
}


void desenhaEstrelas() {
    srand(time(NULL));
    if (verifica == 0) {
        for (int i = 0; i < 20; ++i) {  
            for (int j = 0; j < 20; ++j) {//gera numero aleatorio em x, y, z para ciraçao das estrelas
                matrixX[i][j] = (float)rand() / RAND_MAX * 10.0 - 5.0;
                matrixY[i][j] = (float)rand() / RAND_MAX * 10.0 - 5.0;
                matrixZ[i][j] = (float)rand() / RAND_MAX * 10.0 - 5.0;
            }
        }
        verifica = 1; 
    }
    
    glBegin(GL_POINTS);
    for (int i = 0; i < 20; ++i) {
        for (int j = 0; j < 20; ++j) {
            glVertex3f(matrixX[i][j], matrixY[i][j], matrixZ[i][j]);
        }
    }
    glEnd();
}

void DesenhaCena() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();


    if (modo == 'a') {
        glTranslatef(0.0, 0.0, zz);
        glRotatef(b, 1.0, 0.0, 0.0);
        glRotatef(a, 0.0, 1.0, 0.0);
    }

    if (modo == 'g') {
        gluLookAt(0.0, 0.5, zz, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
    }
    // Desenha a sol (fixo)
    glColor3ub(255, 255, 0);
    glutSolidSphere(0.14, 50, 50);
    

    // Desenha as estrelas
    glColor3f(1.0, 1.0, 1.0);
    desenhaEstrelas();

    // Desenha a planetas
    DesenhaMercurio(anguloME);
    DesenhaVenos(anguloV);
    DesenhaTerra(anguloT);
    DesenhaMarte(anguloM);
    DesenhaJupter(anguloJ);
    DesenhaSaturno(anguloS);
    DesenhaUrano(anguloU);
    DesenhaNeturno(anguloN);
    DesenhaPlutao(anguloP);

    glFlush();
}


void Atualiza(int valor) {
    // Incrementa o ângulo de rotação dos planetas/lua
    anguloME += 1.5;
    anguloV += 1.3;
    anguloT += 1.0;
    anguloM += 0.8;
    anguloJ += 0.6;
    anguloS += 0.4;
    anguloU += 0.2;
    anguloN += 0.1;
    anguloP += 0.08;

    glutPostRedisplay();
    glutTimerFunc(16, Atualiza, 0); // Chama a função novamente após 16 ms
}

void inicia(){
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glEnable(GL_DEPTH_TEST);
}


void resize(int w, int h) {

    glViewport(0, 0, (GLsizei)w, (GLsizei)h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(65.0, (GLdouble)w / h, 1.0, 100.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void GerenciaMouse(int button, int state, int x, int y)
{
    cout << zz;
    if (button == GLUT_LEFT_BUTTON)
        if (state == GLUT_DOWN)
        {
            if (zz <= -1.0)
                zz += 0.1;
        }
    if (button == GLUT_RIGHT_BUTTON)
        if (state == GLUT_DOWN)
        {
            if (zz >= -4.0)
                zz -= 0.1;
            
        }
    if (button == GLUT_MIDDLE_BUTTON) {
        if (state == GLUT_DOWN)
        {
            zz = -2;
            a = 0;
            b = 15;
        }
    }
}

void MouseAndandoNaoPressionado(int x, int y)
{

     a = x, b = y;
 
     
     //cout << a, b;
}

void processaTeclas(unsigned char key, int x, int y) {


    if (key == 27) {
        exit(0);
    }

    if (key == 'f') {
        if (!telacheia) {
            glutFullScreen();
            telacheia = true;
        }
        else {
            glutReshapeWindow(800,800);
            glutPositionWindow(0, 0);
            telacheia = false;
        }
        
    }

    if (key == 'a') {
        modo = key;
    }

    if (key == 'g') {
        modo = key;
    }
}

int main() {
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 800);
    glutInitWindowPosition(10, 10);
    glutCreateWindow("Lua Orbitando");
    glutDisplayFunc(DesenhaCena);
    glutReshapeFunc(resize);
    inicia();

    glutTimerFunc(0, Atualiza, 0);
    glutPassiveMotionFunc(MouseAndandoNaoPressionado);
    glutMouseFunc(GerenciaMouse);
    glutKeyboardFunc(processaTeclas);


    glutMainLoop();
    return 0;
}