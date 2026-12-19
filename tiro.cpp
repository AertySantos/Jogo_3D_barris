#include "tiro.h"
#include <math.h>
#include <GL/glut.h>


void Tiro::DesenhaCirc(GLint radius, GLfloat R, GLfloat G, GLfloat B)
{
     glColor3f(R, G, B);
    
    
    glBegin(GL_TRIANGLE_FAN);

        glVertex2f(0.0f, 0.0f); // centro

        for (int i = 0; i <= 360; i+= 1) {
            float angulo = i * 3.14159f / 180.0f;

            glVertex2f(
                raio * cos(angulo),
                raio * sin(angulo)
            );
        }

    glEnd();
}

void Tiro::DesenhaTiro(GLfloat x, GLfloat y)
{
    glPushMatrix();
        glTranslatef(gX, gY, gZ);
        glColor3f(0.1, 0.1, 0.1);
        glutSolidSphere(raio, 10, 10);
    glPopMatrix();
}

void Tiro::Move(GLfloat tempo)
{
    gX += gVel * gDx * tempo * 100.0f;
    gY += gVel * gDy * tempo * 100.0f;
    gZ += gVel * gDz * tempo * 100.0f;
}

bool Tiro::Valido(GLfloat h, GLfloat w)
{
    bool invalido = true;

    GLfloat cima,baixo,ladoEsq,ladoDir;
    

    cima = h;
    baixo = -h;
    ladoDir = w;
    ladoEsq = -w;

    if ((gX + raio <= ladoEsq) || (gX - raio >= ladoDir)) {
        invalido = false;
    }


    if ((gY + raio <= baixo) || (gY - raio >= cima)) {
         invalido = false;
    }
    
    if (gZ - raio < 0) {// colidiu com chao
        invalido = false;
    }

    if (gZ > h) {// subiu demais
        invalido = false;
    }

    return invalido;
}
