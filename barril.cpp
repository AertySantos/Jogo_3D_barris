#include "barril.h"
#include <GL/glut.h>
#include <math.h>
#include <cstdio>
#include <cstdlib>
#define DISTANCIA_MAX 700// puxar o height
#define INC_KEY 1
meshes* Barril::modelo = nullptr;
int Barril::idModelo = -1;
meshes* Barril::modeloInimigo = nullptr;
int Barril::animInimigo = -1;
GLfloat Barril::minX; 
GLfloat Barril::maxX;
GLfloat Barril::minY;
GLfloat Barril::maxY;
GLfloat Barril::minZ;
GLfloat Barril::maxZ;
meshes* Barril::modRifle = nullptr;
int Barril::idRifle = -1;


void Barril::SetModelo(meshes* m, int id)
{
    modelo = m;
    idModelo = id;
    vector<verticeStrip>& v = m->vecMeshes[id][0].vertsS;
    minX = minY = minZ = 1e9;
    maxX = maxY = maxZ = -1e9;
    for (int i = 0; i < v.size(); i++) {
        if (v[i].vPos.x < minX) minX = v[i].vPos.x;
        if (v[i].vPos.x > maxX) maxX = v[i].vPos.x;
        if (v[i].vPos.y < minY) minY = v[i].vPos.y;
        if (v[i].vPos.y > maxY) maxY = v[i].vPos.y;
        if (v[i].vPos.z < minZ) minZ = v[i].vPos.z;
        if (v[i].vPos.z > maxZ) maxZ = v[i].vPos.z;
    }
}
void Barril::GetAtirar() {

    tempoDecorrido = glutGet(GLUT_ELAPSED_TIME);
    int dif = tempoDecorrido - inicio;

    if(abs(dif) >= frequencia) {
        inimigoAtira = true;
        inicio = tempoDecorrido;
    } 
    
}

Tiro* Barril::AtiraInimigo(GLfloat v)
{   // as coordenadas do inimigo sao relativas ao barril
    GLfloat p[3], d[3];
    inimigo->GetPontaArma(p, d);
    p[0] += gX;
    p[1] += gY;

    return new Tiro(p[0], p[1], p[2],  d[0], d[1], d[2],  v, inimigo->GetRaio() / 4);
}

void Barril::DesenhaCirc(GLint radius, GLfloat R, GLfloat G, GLfloat B)
{
     glColor3f(R, G, B);
    
    float raio = radius;
    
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

void Barril::DesenhaRect(GLint width, GLint height,  GLfloat R, GLfloat G, GLfloat B)
{
    glColor3f(R, G, B);
    glBegin(GL_QUADS);
        glVertex2f(-width, 0);//inferior esq
        glVertex2f(width, 0);//inferir dir
        glVertex2f(width, height);//superior dir
        glVertex2f(-width, height);//superior esq
    glEnd();
}

void Barril::ImprimeInimigo(GLfloat x, GLfloat y)
{
    inimigo->SetgVel(gVel); // velocidade animacao
    inimigo->Desenha();

}

void Barril::ImprimePlacar(GLfloat x, GLfloat y){
    glColor3f(0.0, 0.0, 0.0);
    //Cria a string a ser impressa
    char *tmpStr;
    char str[100];
    sprintf(str, "%d", vida );
    //Define a posicao onde vai comecar a imprimir
    glRasterPos2f(largura-30, altura / 2);
    //Imprime um caractere por vez
    tmpStr = str;

    while( *tmpStr ){
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *tmpStr);
        tmpStr++;
    }
}


void Barril::DesenhaBarril(GLfloat x, GLfloat y)
{
    glPushMatrix();
        glTranslatef(gX, gY + altura/2, altura/2);// centro do cilindro

        if (modelo) {
            glPushMatrix();
                glRotatef(anguloRolagem, 1, 0, 0);// rola em torno do eixo x
                glScalef(2*largura / (maxX - minX),// comprimento = largura do XML
                         altura   / (maxY - minY),// diametro
                         altura   / (maxZ - minZ));
                glTranslatef(-(minX + maxX)/2,// centro do modelo na origem
                             -(minY + maxY)/2,
                             -(minZ + maxZ)/2);
                glColor3f(1, 1, 1);
                modelo->draw(idModelo, 0);
            glPopMatrix();
        }

        //vida barril
        glDisable(GL_LIGHTING);           
        glDisable(GL_TEXTURE_2D);
        glColor3f(0, 1, 0);//verde

        char str[10];
        sprintf(str, "%d", vida);
        glRasterPos3f(largura -altura/3, -altura/3-altura/3, 0);
        for (char* c = str; *c; c++) {
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
        }

        glEnable(GL_LIGHTING);
        glColor3f(1, 1, 1);
    glPopMatrix();

    if (IsInimigoAtivo()) {
        glPushMatrix();
            glTranslatef(gX, gY, 0);    
            ImprimeInimigo(gX, gY);//gY = altura/2 e o zBase = altura do inimigo
        glPopMatrix();
    }
}
void Barril::Move(GLfloat tempo)
{

    GLfloat dist = gVel * tempo * 40.0f;       
    gY -= dist;
    anguloRolagem += dist / (altura / 2) * 180.0f / 3.14159f; // em graus
    inimigo->AtualizaAnim(tempo);
  
}


void Barril::DiminuiVida(int v)
{
    vida -= v;
    if (vida < 0) {
        vida = 0;
    }

}

bool Barril::Valido(GLfloat h)
{
    GLfloat dx = gX - gXInit;
    GLfloat dy = gY - gYInit;
    GLfloat distancia = sqrt(dx*dx + dy*dy);
    GLfloat rr = h + altura;
    //printf("Distancia %f rr %f\n", distancia, rr);
    return distancia < h + 2*altura;
}

bool Barril::Atingido(Tiro *tiro)
{
    GLfloat xTiro, yTiro, raio;
    GLfloat cima,baixo,ladoEsq,ladoDir;
    GLfloat pertoX, pertoY;

    GLfloat zTiro = tiro->GetZ();
    if (zTiro - tiro->getR() > altura) {
        return false;// passou por cima do barril
    }
    tiro->GetPos(xTiro, yTiro);
    raio = tiro->getR();

    cima = gY + altura;
    baixo = gY;
    ladoDir = gX + largura;
    ladoEsq = gX - largura;

    
    if(xTiro > ladoDir){
        pertoX = ladoDir;
    }else if (xTiro < ladoEsq){
        pertoX = ladoEsq;
    }else{
        pertoX = xTiro;
    }

    if(yTiro < baixo){
        pertoY = baixo;
    }else if(yTiro > cima){
        pertoY = cima;
    }else{
        pertoY = yTiro;
    }

    
    GLfloat dx =  pertoX - xTiro;
    GLfloat dy =  pertoY - yTiro;
    
    GLfloat distancia = sqrt(dx*dx + dy*dy);

    return distancia < raio;
}

bool Barril::AtingiPers(Personagem *personagem)
{
    GLfloat xPers, yPers, raio;
    GLfloat cima,baixo,ladoEsq,ladoDir;
    GLfloat pertoX, pertoY;

    personagem->GetPos(xPers, yPers);
    raio = personagem->ObtemRaio();

    cima = gY + altura;
    baixo = gY;
    ladoDir = gX + largura;
    ladoEsq = gX - largura;

    
    if(xPers > ladoDir){
        pertoX = ladoDir;
    }else if (xPers < ladoEsq){
        pertoX = ladoEsq;
    }else{
        pertoX = xPers;
    }

    if(yPers < baixo){
        pertoY = baixo;
    }else if(yPers > cima){
        pertoY = cima;
    }else{
        pertoY = yPers;
    }

    
    GLfloat dx =  pertoX - xPers;
    GLfloat dy =  pertoY - yPers;
    
    GLfloat distancia = sqrt(dx*dx + dy*dy);

    return distancia < raio;
}

    
void Barril::Mirar(Personagem *personagem, GLfloat tp)
{
    //vetor do inimigo ate o personagem
    GLfloat ex = GetInimigoX();
    GLfloat ey = GetInimigoY();
    GLfloat dx = personagem->ObtemX() - ex;
    GLfloat dy = personagem->ObtemY() - ey;
    GLfloat angJogador = atan2(dy, dx) * 180.0f / M_PI; //em qual angulo esta o personagem   
    GLfloat angFrente  = 90.0f + inimigo->GetTheta1();  //para onde o inimigo esta olhando   
    GLfloat alvoYaw = angJogador - angFrente; // quanto a arma precisa de girar

    while (alvoYaw >  180) {
         alvoYaw -= 360;
    }
                     
    while (alvoYaw < -180){
        
        alvoYaw += 360;
    }
    //limite da arma
    if (alvoYaw >  30){
        alvoYaw =  30;
    } 
                            
    if (alvoYaw < -30){
        alvoYaw = -30;
    }
    
    GLfloat atual = inimigo->GetPosArm(); //angulo atual 
    GLfloat passo = 60.0f * tp; 
    if      (alvoYaw > atual + passo){
        atual += passo;
    }else if (alvoYaw < atual - passo){ 
        atual -= passo;
    }else{
        atual  = alvoYaw;
    }                              
    inimigo->SetPosArm(atual);

   
    GLfloat distH = sqrt(dx*dx + dy*dy);
    GLfloat zArma = altura + 0.75f * inimigo->GetAltura();   
    GLfloat zAlvo = 0.6f * personagem->GetAltura();            
    GLfloat pitch = atan2(zAlvo - zArma, distH) * 180.0f / M_PI;
    
    if (pitch >  30){
        pitch =  30;
    } 
    if (pitch < -30){
        pitch = -30;
    }
    inimigo->SetPitch(pitch);
}


GLfloat Barril::linhaMira(GLfloat x, GLfloat y, GLfloat tp)
{
    GLfloat dx = x - inimigo->GetBaseArmX();//x da posicao da arma 
    GLfloat dy = y - inimigo->GetBaseArmY();//y da posicao da arma
    GLfloat anguloA = atan2(dy, dx) * 180.0f / 3.14159f;//inimigo
    GLfloat anguloB = inimigo->GetAngulo( GetInimigoX(), GetInimigoY(), gDirectionAng);
    anguloB= anguloB * 180.0f / 3.14159f;
    GLfloat dif = fabs(anguloA - anguloB);
   
    int rap = 0;
    if(dif >3){

        rap = 2;

    }else{

        rap = 1;
    }

    if (dif > 1.0f) {

        if (anguloA > anguloB) {

        
            inimigo->GiraArmaTempo(rap, tp);///////////////////////////////////////////////////
            

        } else {

            
                inimigo->GiraArmaTempo( -rap, tp);///////////////////////////////////////////////////////////////////////////
            
        }
       
    }
    
    GLfloat previa = inimigo->GetPosArm();
    if(previa > 30){
        inimigo->SetPosArm(30.0f);
    }else if(previa < -30){
        inimigo->SetPosArm(-30.0f);
    }
   
    return dif;
    
}

bool Barril::InimigoAtingido(Tiro* tiro)
{
    if (!IsInimigoAtivo()) return false;

    GLfloat tx, ty;
    tiro->GetPos(tx, ty);
    GLfloat tz = tiro->GetZ();

    GLfloat dx = tx - GetInimigoX();

    GLfloat dy = ty - GetInimigoY();
    bool dentroCirculo = sqrt(dx*dx + dy*dy) < inimigo->GetRaio()/4 + GetRaioColisao();
    bool dentroAltura  = (tz >= altura) && (tz <= altura + inimigo->GetAltura());
    
    return dentroCirculo && dentroAltura;
}

GLfloat Barril::GetOlho(){
    GLfloat olho = 0;
    olho = altura +0.9*inimigo->GetAltura();
    return olho;
}


