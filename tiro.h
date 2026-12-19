#ifndef TIRO_H
#define	TIRO_H
#include <GL/gl.h>
#include <GL/glu.h>

class Tiro {
    GLfloat gXInit; 
    GLfloat gYInit; 
    GLfloat gX; 
    GLfloat gY; 
    GLfloat gDirectionAng;
    GLfloat gVel;
    GLfloat raio;
    GLfloat gZ;
    GLfloat gDx;
    GLfloat gDy;
    GLfloat gDz;
private:
    void DesenhaCirc(GLint radius, GLfloat R, GLfloat G, GLfloat B);
    void DesenhaTiro(GLfloat x, GLfloat y);
public:
    Tiro(GLfloat x, GLfloat y, GLfloat z, GLfloat dx, GLfloat dy, GLfloat dz, GLfloat vel, GLfloat r){
        gX = x;  
        gY = y;  
        gZ = z;
        gDx = dx;  
        gDy = dy;  
        gDz = dz;
        gVel = vel;  
        raio = r;
    };

    Tiro(GLfloat x, GLfloat y, GLfloat directionAng, GLfloat gv, GLfloat r){
        gXInit = x; 
        gYInit = y; 
        gX = x; 
        gY = y; 
        gDirectionAng = directionAng; 
        gVel = gv;
        raio = r;
    };
    void Desenha(){ 
        DesenhaTiro(gX, gY);
    };
    void Move(GLfloat tempo);
    bool Valido(GLfloat h, GLfloat w);
    GLfloat getR(){
        return raio;
    };
    void GetPos(GLfloat &xOut, GLfloat &yOut){
        xOut = gX;
        yOut = gY;
    };
    GLfloat GetZ(){ return gZ; };
};

#endif	/* TIRO_H */

