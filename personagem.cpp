#include "personagem.h"
#include <math.h>
#include <iostream>
#include <GL/glut.h>

//Funcao auxiliar para normalizar um vetor a/|a|
void normalize(float a[3])
{
    double norm = sqrt(a[0]*a[0]+a[1]*a[1]+a[2]*a[2]); 
    a[0] /= norm;
    a[1] /= norm;
    a[2] /= norm;
}

//Funcao auxiliar para fazer o produto vetorial entre dois vetores a x b = out
void cross(float a[3], float b[3], float out[3])
{
    out[0] = a[1]*b[2] - a[2]*b[1];
    out[1] = a[2]*b[0] - a[0]*b[2];
    out[2] = a[0]*b[1] - a[1]*b[0];
}


void ChangeCoordSys(
        GLdouble ax, GLdouble ay, GLdouble az, 
        GLdouble bx, GLdouble by, GLdouble bz, 
        GLdouble upx, GLdouble upy, GLdouble upz)
{
    float x[3], y[3], z[3];
    GLfloat m[4][4] = { 1,0,0,0,
                        0,1,0,0,
                        0,0,1,0,
                        0,0,0,1};


    float upVec[3] = { (float)upx, (float)upy, (float)upz };

    // novo Y: direcao do cano, de B para A
    y[0] = ax - bx;
    y[1] = ay - by;
    y[2] = az - bz;
    normalize(y);

    // novo X: perpendicular ao cano e ao up
    cross(y, upVec, x);
    normalize(x);

    // novo Z: o "up" corrigido, perpendicular a X e Y
    cross(x, y, z);

    // Coluna 0 = eixo X
    m[0][0] = x[0]; m[0][1] = x[1]; m[0][2] = x[2];
    // Coluna 1 = eixo Y
    m[1][0] = y[0]; m[1][1] = y[1]; m[1][2] = y[2];
    // Coluna 2 = eixo Z

    m[2][0] = z[0]; m[2][1] = z[1]; m[2][2] = z[2];
    
    // Coluna 3 = translacao (ponto B)
    m[3][0] = bx;   m[3][1] = by;   m[3][2] = bz;

    glMultMatrixf(&m[0][0]);
}

void Personagem::DesenhaRect(GLint width, GLint height,  GLfloat R, GLfloat G, GLfloat B)
{
    glColor3f(R, G, B);
    glBegin(GL_QUADS);
        glVertex2f(-width, 0);//inferior esq
        glVertex2f(width, 0);//inferir dir
        glVertex2f(width, height);//superior dir
        glVertex2f(-width, height);//superior esq
    glEnd();
}

void Personagem::DesenhaRectArm(GLint width, GLint height,  GLfloat R, GLfloat G, GLfloat B, GLfloat raio)
{
    glColor3f(R, G, B);
    glBegin(GL_QUADS);
        glVertex2f(-width, -raio);//inferior esq
        glVertex2f(width, -raio);//inferir dir
        glVertex2f(width, (height-raio));//superior dir
        glVertex2f(-width, (height-raio));//superior esq
    glEnd();
}


void Personagem::SetRifle(meshes* r, int id, GLfloat fracao, GLfloat y)
{
    rifle = r;
    idRifle = id;
    poslateral = y;
    vector<verticeStrip>& v = r->vecMeshes[id][0].vertsS;
    rMinX = rMinY = rMinZ = 1e9;
    rMaxX = rMaxY = rMaxZ = -1e9;
    for (int i = 0; i < v.size(); i++) {
        if (v[i].vPos.x < rMinX){ 
            rMinX = v[i].vPos.x;
        }

        if (v[i].vPos.x > rMaxX){
             rMaxX = v[i].vPos.x;
        }

        if (v[i].vPos.z < rMinZ){
            rMinZ = v[i].vPos.z;
        } 
        if (v[i].vPos.z > rMaxZ){
            rMaxZ = v[i].vPos.z;
        } 

        if (v[i].vPos.y < rMinY){
            rMinY = v[i].vPos.y;
        } 

        if (v[i].vPos.y > rMaxY) {

            rMaxY  = v[i].vPos.y;
            pontaX = v[i].vPos.x;      
            pontaY = v[i].vPos.y; 

            pontaZ = v[i].vPos.z;
        }
    }
    GLfloat alturaModelo = GetAltura() / escala;
    escalaRifle = (fracao * alturaModelo) / (rMaxY - rMinY);

    pontaX = 0.000805598f;//correcao manual da ponta
    pontaY = rMaxY;
    pontaZ = 0.90f;//correcao manual da ponta
  
}

void Personagem::SetModelo(meshes* m, int animRef, GLfloat ft){

    modelo = m;
    fatorAltura = ft;

    GLfloat minY = 1e9;
    GLfloat maxY = -1e9;

    // mede a altura do modelo no 1o quadro da animação de referência
    vector<verticeStrip>& v = m->vecMeshes[animRef][0].vertsS;
    
    for (int i = 0; i < v.size(); i++) {
        if (v[i].vPos.y < minY) minY = v[i].vPos.y;
        if (v[i].vPos.y > maxY) maxY = v[i].vPos.y;
    }
    minYMod = minY;
    escala = GetAltura() / (maxY - minY); 
}


void Personagem::SetAnim(int nova, bool lp, int sent)
{
    if (!modelo || nova < 0) 
        return;

    if (nova == animAtual && sent == sentido) 
        return;  

    animAtual = nova;
    loop = lp;
    sentido = sent;
    tempoFrame = 0;
    animFim = false;

    int n = modelo->vecMeshes[nova].size();

    if (sent > 0) {
        frame = 0;//para frente         
    } else {
        frame = n - 1;//para tras     
    }
}

void Personagem::AtualizaAnim(GLfloat dt)
{
    if (!modelo || animAtual < 0) return;

    int n = modelo->vecMeshes[animAtual].size();
    const GLfloat duracaoQuadro = 1.0f / 60;//60 quadros/segundos

    tempoFrame += dt;
    while (tempoFrame >= duracaoQuadro) {
        tempoFrame -= duracaoQuadro;
        if (loop) {
            frame += sentido;
            if (frame >= n){
                frame = 0;//passou do ultimo recebe o primeiro
            }else if(frame < 0){
                frame = n-1;
            }  
        } else if (frame < n - 1) {
            frame++;
        } else {
            animFim = true;                
        }
    }
}

void Personagem::DesenhaModelo()
{
    //corpo
    glPushMatrix();
        glTranslatef(gX, gY, zBase);
        glRotatef(gTheta1 + gArm*(1 - rArma), 0, 0, 1);      
        glRotatef(180, 0, 0, 1);
        glRotatef(90, 1, 0, 0);
        glScalef(escala, escala, escala);
        glTranslatef(0, -minYMod, 0);
        glColor3f(1, 1, 1);
        modelo->draw(animAtual, frame);
    glPopMatrix();

   
    if (rifle && idRifle >= 0) {
        Mat4 M = MatrizArma();
        GLfloat gl[16];
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                gl[j*4 + i] = M.m[i*4 + j];

        glPushMatrix();
            glMultMatrixf(gl);
            glColor3f(1, 1, 1);                 
            rifle->draw(idRifle, 0);//aplica a textura
        glPopMatrix();
 
    }

    
}

void Personagem::DesenhaCirc(GLint radius, GLfloat R, GLfloat G, GLfloat B)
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

void Personagem::DesenhaCabeca()
{
    glPushMatrix();
        DesenhaCirc(raio, rp, gp, bp);//Desenha a cabeca
    glPopMatrix();
}


void Personagem::animacaoPerna(GLfloat tempo)
{

    int tempoAtual = glutGet(GLUT_ELAPSED_TIME);
    GLfloat td = (tempoAtual - GetTempoAnin()) / 1000.0f;
    
    
    if (td < 0.0010f) {
        return;
    }

    SetTempoAnim(tempoAtual);

    if(td > 0.05f){
        td = 0.05f;
    }

    GLfloat vel =gVel*12.0f*td;
    GLfloat lms = raio+raio/2.0f+raio/10.0f;
    GLfloat lmi = raio;
    GLfloat pa = (raio/10.0f)*vel;

    if((pernaD >= lms)){
      
        pos = GL_TRUE;
       
    }else if((pernaE >= lms)){
        
        pos = GL_FALSE;
       
    }
    

    if (pos){

            pernaE += pa;

            if(fabs(pernaD)< lmi){
                pernaE = lmi;
                
            }
                
            pernaD = -pernaE;

        }else{
            pernaD += pa;

            if(fabs(pernaD)< lmi){
                pernaD = lmi;
                
            }
                
            pernaE = -pernaD;
            
        }

}

void Personagem::DesenhaPerna(GLfloat raio)
{
    glPushMatrix();
    glTranslatef(raio-(raio/3), 0, 0);//4

    DesenhaRect((raio/5), pernaD, 0, 0, 0);//

    glTranslatef(-raio +(raio/3), 0, 0);//posicao 00 5
    glTranslatef(-raio +(raio/3), 0, 0);//6
   
    DesenhaRect((raio/5), pernaE, 0, 0, 0);//perna esquerda//
    glTranslatef(raio -(raio/3), 0, 0);//7

    glPopMatrix();
}

void Personagem::DesenhaPersonagem(GLfloat x, GLfloat y, GLfloat thetaWheel, GLfloat theta1, GLfloat theta2, GLfloat theta3)
{
    
    glPushMatrix();
    glTranslatef(x, y, 0);//Translada mudara o sistema de coordenada do mundo para a base do robo
    glRotatef(theta1, 0, 0, 1);
    DesenhaPerna(raio);//
    
    DesenhaCabeca();
    //DesenhaCabeca2(0, 0, thetaWheel, 0.61, 0.73, 0.35);
    glTranslatef(raio, 0, 0);//3
    glTranslatef((raio/5), 0,0);//arma//2
    //DesenhaCabeca2(0, 0, thetaWheel, 0.61, 0.73, 0.35);
    glRotatef(gArm, 0, 0, 1);//1

    DesenhaRectArm(raio/5, 4*raio, 0.70, 0.31, 0.30, raio);//0
    glRotatef(-gArm, 0, 0, 1);

    glTranslatef(-raio, 0, 0);
    glTranslatef(-(raio/5), 0,0);//volta ao centro
    
    glPopMatrix();

}

void Personagem::RodaBraco1(GLfloat inc, GLfloat tempo)
{  
    animacaoPerna(tempo);
    GLfloat vel = 2.0f*90.0f;
    gTheta1+=tempo*inc*vel;
  
}

void Personagem::GiraArma(GLfloat inc, GLfloat tempo)
{   
    
    gArm +=inc;
    if (gArm >  30) 
    { 
        gArm =  30;
    }

    if (gArm < -30) 
    { 
        gArm = -30;
    }

}

void Personagem::GiraArmaVertical(GLfloat inc)
{
    gPitch += inc;
    if (gPitch >  30)
    { 
        gPitch =  30;
    }
    if (gPitch < -30){ 
        
        gPitch = -30;
    }
}

void Personagem::GiraArmaTempo(GLfloat inc, GLfloat tempo)
{   
    
    gArm +=inc*10.0f*tempo;

}

void RotatePoint(GLfloat x, GLfloat y, GLfloat angle, GLfloat &xOut, GLfloat &yOut){
    GLfloat rad = angle * 3.14159f / 180.0f;
    xOut = x * cos(rad) - y * sin(rad);
    yOut = x * sin(rad) + y * cos(rad);
}

Mat4 Identidade4()
{
    Mat4 r = {{1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1}};
    return r;
}

Mat4 Translacao4(GLfloat tx, GLfloat ty, GLfloat tz)
{
    Mat4 r = {{1,0,0,tx, 0,1,0,ty, 0,0,1,tz, 0,0,0,1}};
    return r;
}

Mat4 Escala4(GLfloat s)
{
    Mat4 r = {{s,0,0,0, 0,s,0,0, 0,0,s,0, 0,0,0,1}};
    return r;
}

Mat4 RotX4(GLfloat graus)
{
    GLfloat r1 = graus * 3.14159265f / 180.0f, c = cos(r1), s = sin(r1);
    Mat4 r = {{1,0,0,0,  0,c,-s,0,  0,s,c,0,  0,0,0,1}};
    return r;
}

Mat4 RotZ4(GLfloat graus)                                    
{
    GLfloat r1 = graus * 3.14159265f / 180.0f, c = cos(r1), s = sin(r1);
    Mat4 r = {{c,-s,0,0,  s,c,0,0,  0,0,1,0,  0,0,0,1}};
    return r;
}

Mat4 MultMat4(const Mat4 &A, const Mat4 &B)// A * B
{
    Mat4 r;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) {
            GLfloat soma = 0;
            for (int k = 0; k < 4; k++)
                soma += A.m[i*4+k] * B.m[k*4+j];
            r.m[i*4+j] = soma;
        }
    return r;
}

Mat4 Coordenadas(GLfloat ax, GLfloat ay, GLfloat az, GLfloat bx, GLfloat by, GLfloat bz, GLfloat upx, 
    GLfloat upy, GLfloat upz)
{
    float x[3], y[3], z[3];
    float upVec[3] = {upx, upy, upz};
    y[0] = ax - bx;  
    y[1] = ay - by;  
    y[2] = az - bz;

    normalize(y);
    cross(y, upVec, x);  normalize(x);                 
    cross(x, y, z);                      

    Mat4 r = {{ x[0], y[0], z[0], bx,
                x[1], y[1], z[1], by,
                x[2], y[2], z[2], bz,
                0,    0,    0,    1 }};
    return r;
}


Mat4 Personagem::MatrizArma()
{
    mesh& m = modelo->vecMeshes[animAtual][frame];
    POS B = m.vertsPos[pontoPosicaoArma];   //vertice do mashlab
    POS A = B;// o z é para frente
    A.z += 1; //um ponto a frente para pegar a direcao

    
    Mat4 M = Identidade4();
    M = MultMat4(Escala4(escalaRifle), M);//tamanho do rifle
    M = MultMat4(RotX4(gPitch), M);//mira (pitch)
    M = MultMat4(RotZ4(gArm*rArma), M);//mira esquerda/direita
    M = MultMat4(Translacao4(poslateral, 0, 0.02f), M);
    M = MultMat4(Coordenadas(A.x, A.y, A.z,    // sistema no ombro
                             B.x, B.y, B.z, 0, 1, 0), M);
    M = MultMat4(Translacao4(0, -minYMod, 0), M);//pes no chao
    M = MultMat4(Escala4(escala), M);//tamanho do boneco
    M = MultMat4(RotX4(90), M);//eixos do modelo

    M = MultMat4(RotZ4(180), M);
    M = MultMat4(RotZ4(gTheta1 + gArm*(1 - rArma)), M);//direcao + mira (yaw)
    M = MultMat4(Translacao4(gX, gY, zBase), M); //posicao do jogador
    return M;
}

void Personagem::GetPontaArma(GLfloat p[3], GLfloat d[3])
{
    Mat4 M = MatrizArma();
    GLfloat ponto[4] = {pontaX, pontaY, pontaZ, 1};   
    GLfloat dir[4]   = {0, 1, 0, 0};                 

   
    for (int i = 0; i < 3; i++) {
        p[i] = 0;  d[i] = 0;
        for (int k = 0; k < 4; k++) {
            p[i] += M.m[i*4+k] * ponto[k];
            d[i] += M.m[i*4+k] * dir[k];
        }
    }
    GLfloat n = sqrt(d[0]*d[0] + d[1]*d[1] + d[2]*d[2]);
    d[0] /= n;  d[1] /= n;  d[2] /= n;
}

struct Mat3 {
    GLfloat m[9]; 
};

Mat3 Identidade()
{
    Mat3 r = {{1,0,0, 0,1,0, 0,0,1}};
    return r;
}

Mat3 MatTranslacao(GLfloat tx, GLfloat ty)
{
    Mat3 r = {{1,0,tx, 0,1,ty, 0,0,1}};
    return r;
}

Mat3 MatRotacao(GLfloat thetaGraus)
{
    GLfloat rad = thetaGraus * 3.14159f / 180.0f;
    GLfloat c = cos(rad), s = sin(rad);
    Mat3 r = {{c,-s,0, s,c,0, 0,0,1}};
    return r;
}

Mat3 MultMat(const Mat3 &A, const Mat3 &B) // retorna A * B
{
    Mat3 r;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++) {
            GLfloat soma = 0;
            for (int k = 0; k < 3; k++)
                soma += A.m[i*3+k] * B.m[k*3+j];
            r.m[i*3+j] = soma;
        }
    return r;
}


void Personagem::DesenhaPonto(GLfloat x, GLfloat y, GLfloat raio,
                              GLfloat R, GLfloat G, GLfloat B)
{
    glColor3f(R, G, B);

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);

    for (int i = 0; i <= 360; i++) {
        GLfloat angulo = i * 3.14159265f / 180.0f;

        glVertex2f(
            x + raio * cos(angulo),
            y + raio * sin(angulo)
        );
    }

    glEnd();
}



void Personagem::GetPosTiro(GLfloat x, GLfloat y,
                       GLfloat theta1, GLfloat theta2, GLfloat theta3,
                       GLfloat &xPonta, GLfloat &yPonta, GLfloat &angulo)
{
    
    
    Mat3 M = Identidade();
    
    M = MultMat(MatRotacao(gArm), M);//1
    
    M = MultMat(MatTranslacao(raio/5, 0), M);//2
    M = MultMat(MatTranslacao(raio, 0), M);  //3


    M = MultMat(MatRotacao(theta1), M);  
          
    M = MultMat(MatTranslacao(x, y), M);                  

    GLfloat xBase = M.m[2];
    GLfloat yBase = M.m[5];
    xBaseArm = xBase;
    yBaseArm = yBase;
    
    // PONTA: trata o ponto (0, paddleHeight) como uma translação a mais
    Mat3 Mponta = MultMat(M, MatTranslacao(0, (4*raio) - raio-(raio/10)));
    xPonta = Mponta.m[2];
    yPonta = Mponta.m[5];
       
    angulo = atan2(yPonta - yBase, xPonta - xBase);

}

void Personagem::GetPosPers(GLfloat x, GLfloat y,
                       GLfloat theta1,GLfloat &xPonta, GLfloat &yPonta, GLfloat &angulo)
{
    
    // Construindo a matriz de tras pra frente
    // sempre pre-multiplicando (nova matriz a esquerda da acumulada)
    Mat3 M = Identidade();
    
    M = MultMat(MatRotacao(theta1), M);                 
    M = MultMat(MatTranslacao(x, y), M);                  

    GLfloat xBase = M.m[2];
    GLfloat yBase = M.m[5];

    // PONTA: trata o ponto (0, paddleHeight) como uma translacao a mais
    Mat3 Mponta = MultMat(M, MatTranslacao(0, (raio/5)));
    xPonta = Mponta.m[2];
    yPonta = Mponta.m[5];

    angulo = atan2(yPonta - yBase, xPonta - xBase);
    
}

void Personagem::MoveEmX(GLfloat dx, GLfloat w, GLfloat h, GLfloat tempo) 
{
       
    GLfloat xPontap, yPontap, angulop;
    GetPosPers(gX, gY, gTheta1, xPontap, yPontap, angulop);
    
    const float PI = 3.14159265f;

    
    float radianos = 180 * (PI / 180.0f);

   
    if(dx < 0){
       angulop = angulop + radianos;
    }


    GLfloat novoX = gX + gVel * cos(angulop)*tempo*100;
    GLfloat novoY = gY + gVel * sin(angulop)*tempo*100;
    GLfloat cima,baixo,ladoEsq,ladoDir;
    

    cima = 0;
    baixo = -h;
    ladoDir = w;
    ladoEsq = -w;
    
    bool anima = false;
    if ((novoX - raio >= ladoEsq) &&(novoX + raio <= ladoDir)) {
        gX = novoX;
        anima = true;
    }


    if ((novoY - raio >= baixo) && (novoY + raio <= cima)) {
        gY = novoY;
        anima = true;
    }
    
} 

Tiro* Personagem::AtiraInimigo(GLfloat x, GLfloat y, GLfloat angB, GLfloat velT)
{
    GLfloat xPonta, yPonta, angulo;
    GetPosTiro(x, y, angB, gTheta2, gTheta3, xPonta, yPonta, angulo);
    
    Tiro* novoTiro = new Tiro(xPonta, yPonta, angulo, velT, raio/4);
    return novoTiro;
}

bool Personagem::Atingido(GLfloat x, GLfloat y, GLfloat z)
{
    GLfloat dx = x - gX;
    GLfloat dy = y - gY;
    GLfloat distancia = sqrt(dx*dx + dy*dy);

    bool dentroCirculo = distancia < GetRaioColisao() + raio/4;
   
    bool dentroAltura  = (z >= zBase) && (z <= zBase + GetAltura());
    return dentroCirculo && dentroAltura;

    
}

void Personagem::PontoDaArma(GLfloat lx, GLfloat ly, GLfloat lz, GLfloat out[3])
{
    Mat4 M = MatrizArma();
    GLfloat v[4] = {lx, ly, lz, 1};
    for (int i = 0; i < 3; i++) {
        out[i] = 0;
        for (int k = 0; k < 4; k++) out[i] += M.m[i*4+k] * v[k];
    }
}


GLfloat Personagem::GetAngulo(GLfloat x, GLfloat y, GLfloat angB)
{
    GLfloat xPonta, yPonta, angulo;
    GetPosTiro(x, y, angB, gTheta2, gTheta3, xPonta, yPonta, angulo);
    return angulo;
}

Tiro* Personagem::Atira(GLfloat velT)
{
    GLfloat p[3], d[3];
    GetPontaArma(p, d);
    return new Tiro(p[0], p[1], p[2],  d[0], d[1], d[2],  velT, raio/4);
}