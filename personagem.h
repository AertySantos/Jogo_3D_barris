#ifndef ROBO_H
#define	ROBO_H
#include <GL/gl.h>
#include <GL/glu.h>
#include "tiro.h"
#include "objloader.h"
// Dimensions
#define paddleHeight 80
#define paddleWidth 10
#define baseHeight 40
#define baseWidth 100



struct Mat4 {
    GLfloat m[16];   
};

class Personagem {
    GLfloat gX; 
    GLfloat gY; 
    GLfloat gTheta1; 
    GLfloat gTheta2; 
    GLfloat gTheta3; 
    GLfloat gThetaWheel; 
    GLfloat direction;
    GLfloat raio;
    GLfloat pernaD;
    GLfloat pernaE;
    GLboolean pos;
    GLfloat gArm;
    GLfloat gVel;
    GLfloat angulo;
    GLfloat xBaseArm;
    GLfloat yBaseArm;
    GLfloat rp;
    GLfloat gp;
    GLfloat bp;
    GLfloat tempAnim;

    //modelo e animacao
    meshes* modelo = nullptr;
    int animAtual = -1;
    int frame = 0;
    int sentido = 1;
    bool loop = true;
    bool animFim = false;
    GLfloat tempoFrame = 0;
    GLfloat escala = 1;
    GLfloat minYMod = 0;
    GLfloat fatorAltura =10;
    GLfloat gPitch = 0;
    GLfloat zBase = 0;
    meshes* rifle = nullptr;
    int idRifle = -1;
    GLfloat escalaRifle = 1;
    int pontoArmaAponta = 0;
    int pontoPosicaoArma = 0;
    GLfloat pontaX;
    GLfloat pontaY;
    GLfloat pontaZ;
    GLfloat rArma = 1;
    GLfloat poslateral;//modifica posicao da arma no ombro
    GLfloat rMinX = 0;
    GLfloat rMaxX = 0;
    GLfloat rMinY = 0;
    GLfloat rMaxY = 0;
    GLfloat rMinZ = 0; 
    GLfloat rMaxZ = 0;

private:
    void DesenhaRect(  GLint height, GLint width, 
                    GLfloat R, GLfloat G, GLfloat B);
    void DesenhaCirc(  GLint radius, GLfloat R, 
                    GLfloat G, GLfloat B);
    void DesenhaCabeca();
    void DesenhaPerna( GLfloat raio);
    void DesenhaPersonagem( GLfloat x, GLfloat y, GLfloat thetaWheel, 
                    GLfloat theta1, GLfloat theta2, GLfloat theta3);
    void DesenhaModelo();
    

public:
    Personagem( GLfloat x,  GLfloat y, GLfloat theta1, GLfloat r, GLfloat g, GLfloat b, GLfloat ra, GLfloat gv){
        gX = x; 
        gY = y; 
        gTheta1 = theta1; 
        gTheta2 = 0; 
        gTheta3 = 0; 
        gThetaWheel = 0;
        pos = GL_TRUE;
        gArm = 0;
        angulo = 0;
        rp = r;
        gp = g;
        bp = b;
        raio = ra;
        gVel = gv;
        tempAnim= 0;
        
    };

    void SetPontosArma(int aponta, int posicao){
    pontoArmaAponta = aponta;
    pontoPosicaoArma = posicao;
    };
    
    void SetModelo(meshes* m, int animRef, GLfloat ft);
    void SetRifle(meshes* r, int id, GLfloat fracao, GLfloat y);
    void SetAnim(int n, bool lp, int s);
    void AtualizaAnim(GLfloat dt);
    bool AnimFim(){ 
        return animFim;
    };
    GLfloat GetAltura(){
        return fatorAltura*raio;
    };
    void SetZBase(GLfloat z){
         zBase = z; 
    };
    GLfloat GetZBase(){ 
        return zBase; 
    };
    GLfloat GetRaioColisao(){ 
        return 0.15f * GetAltura(); 
    }; 
    void AjustaPonta(GLfloat dx, GLfloat dz);
    void GiraArmaVertical(GLfloat inc);
    GLfloat GetPitch(){ 
        return gPitch; 
    };
    void SetPitch(GLfloat gp){
        gPitch = gp;
    }
    void Desenha(){ 
        if (modelo && animAtual >= 0){
            DesenhaModelo();
        }
        else{
        DesenhaPersonagem(gX, gY, gThetaWheel, gTheta1, 
                gTheta2, gTheta3);
        }
    };
    bool Atingido(GLfloat x, GLfloat y, GLfloat z);
    void RodaBraco1(GLfloat inc, GLfloat tempo);
    void GiraArma(GLfloat inc, GLfloat tempo);
    void GiraArmaTempo(GLfloat inc, GLfloat tempo);
    void RodaBraco2(GLfloat inc);
    void RodaBraco3(GLfloat inc);
    void GetPosTiro(GLfloat x, GLfloat y,
                       GLfloat theta1, GLfloat theta2, GLfloat theta3,
                       GLfloat &xPonta, GLfloat &yPonta, GLfloat &angulo);
    void GetPosPers(GLfloat x, GLfloat y, GLfloat theta1, GLfloat &xPonta, GLfloat &yPonta, GLfloat &angulo);
    void MoveEmX(GLfloat dx, GLfloat w, GLfloat h, GLfloat tempo);
    void animacaoPerna(GLfloat tempo);
    void DesenhaRectArm(GLint width, GLint height,  GLfloat R, GLfloat G, GLfloat B, GLfloat raio);
    Tiro* Atira(GLfloat v);
    Tiro* AtiraInimigo(GLfloat x, GLfloat y,GLfloat ang, GLfloat v);
    GLfloat GetDirecaoCorpo(){ 
        return gTheta1 + gArm * (1 - rArma); 
    };
    GLfloat GetPontaY(){ return pontaY; };
    GLfloat GetPontaZ(){ return pontaZ; };
    GLfloat GetPosArm(){
        return gArm;
    };
    void PontoDaArma(GLfloat lx, GLfloat ly, GLfloat lz, GLfloat out[3]);
    void SetPosArm(GLfloat ang){
        gArm = ang;
    };
    GLfloat GetRMinX(){ 
        return rMinX; 
    };
    GLfloat GetRMaxX(){ 
        return rMaxX; 
    };
    GLfloat GetRMinY(){ 
        return rMinY; 
    };
    GLfloat GetRMaxY(){ 
        return rMaxY; 
    };
    GLfloat GetRMinZ(){ 
        return rMinZ; 
    };
    GLfloat GetRMaxZ(){ 
        return rMaxZ; 
    };
    GLfloat ObtemX(){
        return gX;
    };
    GLfloat ObtemY(){
        return gY;
    };
    void SetX(GLfloat x){
        gX = x;
    };
    void SetY(GLfloat y){
        gY = y;
    };
    GLfloat ObtemRaio(){
        return raio;
    };
    void SetRaio(GLfloat r){
        raio =r;
    };
    GLfloat GetRaio(){
        return raio;
    };
    void SetgVel(GLfloat vel) {
        gVel = vel;
    };
    
    GLfloat GetgVel() {
        return gVel;
    };

    void GetPos(GLfloat &xOut, GLfloat &yOut){
        xOut = gX;
        yOut = gY;
    };
    void DesenhaCabeca2(GLfloat x, GLfloat y, GLfloat thetaWheel, GLfloat R, GLfloat G, GLfloat B);
    void DesenhaPonto(GLfloat x, GLfloat y, GLfloat raio,
                              GLfloat R, GLfloat G, GLfloat B);

    GLfloat GetAngulo(GLfloat x, GLfloat y, GLfloat angB);
    GLfloat GetBaseArmX(){
        return xBaseArm;
    };
    void SetRArma(GLfloat r){
        rArma = r;
    };
    GLfloat GetBaseArmY(){
        return yBaseArm;
    };
    void SetPernad(GLfloat d){
        pernaD = d+d/10; 
    };
    void SetPernaE(GLfloat e){
        pernaE = -(e+e/10);
    };

    GLfloat GetTempoAnin(){
        return tempAnim;
    };

    void SetTempoAnim(GLfloat tp){
        tempAnim = tp;
    };
    
    void SetTheta1(GLfloat th){
        gTheta1 = th;
    };
    GLfloat GetTheta1(){ 
        return gTheta1; 
    };
    Mat4 MatrizArma();
    void GetPontaArma(GLfloat p[3], GLfloat d[3]);

    void corpoMira(bool op){
        if(op){
            rArma = 1;
           
        }else{
            rArma = 0;
            
        }
    };
    
};

#endif	

