#include <GL/gl.h>
#include <GL/glut.h>
#include <math.h>
#include "personagem.h"
#include "barril.h"
#include "tinyxml.h"
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <random>
#include "objloader.h"
#include "imageloader.h"
#define INC_KEY 1
#define INC_KEYIDLE 0.01

std::vector<Tiro*> listaT;
std::vector<Tiro*> listaI;
std::vector<Barril*> listaB;

std::random_device rd;
std::mt19937 gen(rd());

GLuint tChao; //textura do chao
GLuint tLinhas; //textura das linhas
GLuint tFora; //textura fora da area

meshes modRifle;
int idRifle = -1;
meshes modBarril;   
int idBarril = -1;

meshes modInimigo;
int inimAnda = -1;
int inimDanca = -1;

//Malhas
meshes modPersonagem ;

//ID das meshes lidas
int movIdle = -1;
int movLadoE = -1;
int movFrente = -1;
int movMorre = -1;
int movGiraE = -1;


GLdouble tDiffence = 0;
GLdouble pTime = 0;

GLfloat raioIg = 0;
Barril* ultimobarril = nullptr;
GLfloat sensibilidade = 0.8f;

bool camera1 = true;
bool camera2 = false;
bool camera3 = false;
bool noite = false;
bool mlinha = false;
GLfloat adcenIni = -1.0;//adiciona um valor para visaoinimigo

GLfloat frequencia = 1, gvIng = 5, velti= 5;
GLfloat alturab, largurab, numTirob, nparaGanharb, velbarrilb;
bool qtdBarril = true;
bool pausaBarril = false;
bool desligaTiro = false;
bool ativaInimigo = false;
int qtdAcerto = 1;
int distProxBarril = 0;

bool perdeu = false;
bool ganhou = false;
int xplacar = 0;
//Key status
int keyStatus[256];

// Window dimensions
GLint Width = 0;
GLint Height = 0;

// Viewing dimensions
GLint ViewingWidth = 0;
GLint ViewingHeight = 0;


int animate = 0;
    

Personagem personagem(0,-Height/2, 0, 0.61, 0.73, 0.35, 0, 0); 



int atingido = 0;
static char str[1000];
void * font = GLUT_BITMAP_HELVETICA_18;
int ultXArm = 0;//move arma horizontal
int ultYArm = 0;//vertical

int camera = 1;//1 olho 2 arma 3 terceira pessoa 
GLfloat camY = 0;//giro em volta do jogador
GLfloat camP = 30;//inclinacao
GLfloat zoom = 300;//distancia

bool botaoDireito = false;
int ultXCam = 0, ultYCam = 0;

void camera1func(GLfloat posx, GLfloat posy, GLfloat altura, GLfloat fx, GLfloat fy){
    GLfloat e1x = posx + fx * (0.16f * altura);//posicao da camera no eixo x
    GLfloat e1y = posy + fy * (0.16f * altura);//posicao da camera no eixo 
    GLfloat e1z = 0.95f * altura;//no eixo z

        gluLookAt(e1x, e1y, e1z,//onde a camera esta 
                  e1x + fx * 50, e1y + fy * 50, e1z,//para onde ela olha
                  0, 0, 1);//z aponta para cima
}

void camera2func(GLfloat posx, GLfloat posy, GLfloat altura, GLfloat fx, GLfloat fy){
    GLfloat compRifle = personagem.GetRMaxY() - personagem.GetRMinY();//comprimento do rifle
    GLfloat posOlho[3], posAlvo[3];
        GLfloat locx = 0;// centro da largura 
        GLfloat locy = personagem.GetRMinY() + 0.22f * compRifle;//posicao y 
        GLfloat locz = personagem.GetRMaxZ() * 1.05f;//altura
        personagem.PontoDaArma(locx, locy,locz, posOlho);//devolve os pontos no mundo
        personagem.PontoDaArma(locx, locy + 1, locz, posAlvo);//devolve os pontos no mundo

        gluLookAt(posOlho[0], posOlho[1], posOlho[2],//onde a camera esta
                posAlvo[0], posAlvo[1], posAlvo[2],//para onde olha
                0, 0, 1);//z para cima

}

void camera3func(GLfloat posx, GLfloat posy, GLfloat altura, GLfloat angulo){
    GLfloat cpitch = camP * M_PI / 180;//rotacao vertical
    GLfloat cyaw   = angulo + camY * M_PI / 180;//rotacao horizontal
    GLfloat cx = posx;
    GLfloat cy = posy;
    GLfloat cz = altura / 2;
    GLfloat csyx = -sin(cyaw);
    GLfloat ccyy = cos(cyaw);
    GLfloat ptc = cos(cpitch);
    GLfloat pts = sin(cpitch);

    gluLookAt(cx - csyx * zoom * ptc,//distancia em relacao ao personagem 
                  cy - ccyy * zoom * ptc,
                  cz + zoom * pts,//altura em relacao ao personagem
                  cx, cy, cz,//centro do personagem, o alvo
                  0, 0, 1);
}

void PosicionaCamera()
{
    GLfloat posx  = personagem.ObtemX();//posicao x do jogador
    GLfloat posy  = personagem.ObtemY();//posicao y do jogador
    GLfloat altura= personagem.GetAltura();//altura do jogador
    GLfloat ang = personagem.GetDirecaoCorpo() * M_PI / 180;// conversao para rad
    GLfloat fx  = -sin(ang);
    GLfloat fy = cos(ang);     

    if (camera1 == true) {
        camera1func(posx, posy, altura,fx, fy);
        
    }
    else if (camera2 == true) {
        camera2func(posx, posy, altura, fx,fy);
    }else {
        camera3func(posx, posy, altura, ang);
    }
}

GLuint CarregaTextura(const char* arquivo)
{
    Image* img = loadBMP(arquivo);                   
    GLuint id;
    glGenTextures(1, &id);                          
    glBindTexture(GL_TEXTURE_2D, id);               
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);     
    
    
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);  
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);   
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);       
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);      
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, img->width, img->height,
                 0, GL_RGB, GL_UNSIGNED_BYTE, img->pixels);              
    delete img;                                      
    return id;
}

void ImprimePlacar(GLfloat x, GLfloat y){
    
    //Cria a string a ser impressa
    char *tmpStr;
    if (ganhou)
    {
        glColor3f(0.0, 1.0, 0.0);
        sprintf(str, "Voce Ganhou! Barris destruidos: %d", atingido );
        qtdBarril = false;
        xplacar = 300;//posicao x
    }else if(perdeu){
        qtdBarril = false;
        glColor3f(1.0, 0.0, 0.0);
        sprintf(str, "Voce Perdeu! Barris destruidos: %d", atingido );
        xplacar = 290;
    }else {
        if(noite){
            glColor3f(1.0, 1.0, 1.0);
        }else{
            glColor3f(0.0, 0.0, 0.0);
        }
        sprintf(str, "Barris destruidos: %d", atingido );
        xplacar = 180;
    }
    
    //Define a posicao onde vai comecar a imprimir
    glRasterPos2f(x, y);
    //Imprime um caractere por vez
    tmpStr = str;
    while( *tmpStr ){
    glutBitmapCharacter(font, *tmpStr);
    tmpStr++;
    }
}

void DesenhaChao(GLuint textura, GLfloat r)
{
    GLfloat altura = Height*4;
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, textura);
    glColor3f(1, 1, 1);                       
    glNormal3f(0, 0, 1);                     

    int n = 50;//numero de quadrados em cada eixo                               
    GLfloat dx = (GLfloat)Width  / n;
    GLfloat dy = (GLfloat)altura / n;
    GLfloat rep = r;                          
    GLfloat repE = r * altura/Width;

    glBegin(GL_QUADS);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            GLfloat x0 = -Width/2  + i * dx;
            GLfloat x1 = x0 + dx;
            GLfloat y0 = -altura/2 + j * dy;
            GLfloat y1 = y0 + dy;
            GLfloat s0 = rep * i / n; 
            GLfloat s1 = rep * (i + 1) / n;    
            GLfloat p0 = repE * j / n;  
            GLfloat p1 = repE * (j + 1) / n;
            glTexCoord2f(s0, p0);  glVertex3f(x0, y0, 0);
            glTexCoord2f(s1, p0);  glVertex3f(x1, y0, 0);
            glTexCoord2f(s1, p1);  glVertex3f(x1, y1, 0);
            glTexCoord2f(s0, p1);  glVertex3f(x0, y1, 0);
        }
    }
    glEnd();

    glDisable(GL_TEXTURE_2D);
}

void DesenhaChaoExterno()
{
    GLfloat mar = 0 ;
    if(Width > Height){
        mar = Width;
    }else{
        mar = Height;
    } 

    GLfloat T = 3 * (mar);// maior lado da arena
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, tFora);
    glColor3f(1, 1, 1);
    glNormal3f(0, 0, 1);
    int n = 40;
    GLfloat passo = 2 * T / n;
    GLfloat rep = 30;
    glBegin(GL_QUADS);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            GLfloat x0 = -T + i*passo, x1 = x0 + passo;
            GLfloat y0 = -T + j*passo, y1 = y0 + passo;
            glTexCoord2f(rep*i/n,     rep*j/n);     glVertex3f(x0, y0, -0.5);
            glTexCoord2f(rep*(i+1)/n, rep*j/n);     glVertex3f(x1, y0, -0.5);
            glTexCoord2f(rep*(i+1)/n, rep*(j+1)/n); glVertex3f(x1, y1, -0.5);
            glTexCoord2f(rep*i/n,     rep*(j+1)/n); glVertex3f(x0, y1, -0.5);
        }
    glEnd();
    glDisable(GL_TEXTURE_2D);
}

void ConfiguraLuzes()
{
    if (noite) {

        glDisable(GL_LIGHT0);//desliga a luz do dia
        glEnable(GL_LIGHT1);//liga a lanterna
        GLfloat luzNoite[] = {0.05f, 0.05f, 0.07f,1.0f};//vermelho, verde , azul , alfa

        glLightModelfv(GL_LIGHT_MODEL_AMBIENT, luzNoite);

        GLfloat pa[3], da[3];
        personagem.GetPontaArma(pa, da);// posicao da lanterna
        GLfloat pos[] = {pa[0],pa[1], pa[2], 1.0f};// 1.0f é uma luz pontual
        glLightfv(GL_LIGHT1,GL_POSITION, pos); //onde a luz fica localizada
        glLightfv(GL_LIGHT1, GL_SPOT_DIRECTION, da);//para onde a luz aponta
    } else {
        
        glEnable(GL_LIGHT0);//liga o dia
        glDisable(GL_LIGHT1);//desliga a noite
        GLfloat deDia[] = {0.2f, 0.2f,0.2f, 1.0f}; //vermelho, verde , azul , alfa           
        glLightModelfv(GL_LIGHT_MODEL_AMBIENT,deDia);
        GLfloat posiLuz[] = {0, 0, 500, 1};// posicao da luz
        glLightfv(GL_LIGHT0, GL_POSITION, posiLuz);
    }
}

void trazCena(){

    ConfiguraLuzes();
    DesenhaChaoExterno();
    DesenhaChao(tChao, 4);
    
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE);         
   
    glDepthFunc(GL_LEQUAL);             
    glDisable(GL_LIGHTING);             

    DesenhaChao(tLinhas, 1);         

    glEnable(GL_LIGHTING);
    glDepthFunc(GL_LESS);                 
    glDisable(GL_BLEND);
    

    for (int i = 0; i < listaT.size(); i++) {
        Tiro* tiro = listaT[i];
        if (tiro) tiro->Desenha();
    }
     
    for (int i = 0; i < listaI.size(); i++) {
        Tiro* tiro = listaI[i];
        if (tiro) tiro->Desenha();
       
    }
     personagem.Desenha();

    for (int i = 0; i < listaB.size(); i++) {
        Barril* barril = listaB[i];
        if (barril) barril->Desenha();
    }

}

void TelaInimigo(){
    glViewport(0, 500, 500, 200);
    for (int i = 0; i < listaB.size(); i++) {
        
        Barril* barril = listaB[i];
        if(barril->IsInimigoAtivo() && barril->InimigoVivo()){
            glViewport(0,500,500,200);
            glMatrixMode(GL_PROJECTION);
            glLoadIdentity();
            gluPerspective(50.0,500.0/200.0,10.0,2000);
            glMatrixMode(GL_MODELVIEW);
            glLoadIdentity();
            gluLookAt(barril->GetInimigoX(),barril->GetInimigoY()+ adcenIni, barril->GetOlho(),
            personagem.ObtemX(),personagem.ObtemY(), personagem.GetAltura()/2,
            0,0,1);
        trazCena();
        break;
        }
       
    }

    glViewport(0, 0, 500, 500);
}

void DesenhaMinimapa()
{
    int janelaw = glutGet(GLUT_WINDOW_WIDTH); //tamanho da janela largura   
    int janelah = glutGet(GLUT_WINDOW_HEIGHT); //tamanho da janela altura
    
    int tm = janelaw / 4;// 1/4 da altura da janela 
    int th = janelah / 4;// 1/4 da largura da janela
    glViewport(janelaw - tm, 0, tm, th);//canto inferior direito

    GLfloat piX = (Width/2.0f - (-Width/2.0f)) / tm;
    GLfloat piY = (Height/2.0f - (-Height/2.0f)) / th;

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(-Width/2.0f-piX, Width/2.0f+piX, -Height/2.0f-piY, Height/2.0f +piY, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();


    glDisable(GL_LIGHTING);//cores glColor
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_DEPTH_TEST);//cima do jogo

    //minimapa molde
    glColor3f(0.5f, 0.5f, 0.5f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(-Width/2.0f, -Height/2.0f);
        glVertex2f(Width/2.0f, -Height/2.0f);
        glVertex2f(Width/2.0f, Height/2.0f);
        glVertex2f(-Width/2.0f, Height/2.0f);
    glEnd();
    

    //barris amarelos
    glColor3f(0, 0, 1);
    for (int i = 0; i < listaB.size(); i++) {
        GLfloat mn[3], mx[3];
        listaB[i]->GetCaixa(mn, mx);
        glBegin(GL_QUADS);
            glVertex2f(mn[0], mn[1]);
            glVertex2f(mx[0], mn[1]);
            glVertex2f(mx[0], mx[1]);
            glVertex2f(mn[0], mx[1]);
        glEnd();
        
    }

    // inimigos vermelhos
    glPointSize(8);
    glColor3f(1, 0, 0);
    glBegin(GL_POINTS);
    for (int i = 0; i < listaB.size(); i++) {
        if (listaB[i]->IsInimigoAtivo()) {
            glVertex2f(listaB[i]->GetInimigoX(), listaB[i]->GetInimigoY());
        }
    }
    glEnd();

    //personagem verde
    glPointSize(8);
    glColor3f(0, 1, 0);
    glBegin(GL_POINTS);
        glVertex2f(personagem.ObtemX(), personagem.ObtemY());
    glEnd();

    //deixa tudo como estava
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glViewport(0, 0, 500, 500);       
}

void reiniciar(){

    adcenIni = -1;

    for (int i = 0; i < listaB.size(); i++) {
        Barril* barril = listaB[i];
        barril->DeletaInimigo();
        delete barril;
    }
    listaB.clear();
    for (int i = 0; i < listaT.size(); i++) delete listaT[i];
    listaT.clear();
    for (int i = 0; i < listaI.size(); i++) delete listaI[i];
    listaI.clear();
    personagem.SetX(0);
    personagem.SetY((-Height/2)+personagem.GetRaio());
    personagem.SetTheta1(0.0);
    ganhou = false;
    perdeu = false;
    qtdBarril = true;
    atingido = 0;
    qtdAcerto = nparaGanharb;
    personagem.SetPosArm(0);//angulo horizontal
    personagem.SetPitch(0);//angulo vertical

    ultimobarril = nullptr;
   // ResetKeyStatus();
   
    pTime = glutGet(GLUT_ELAPSED_TIME);
    tDiffence = 0;
    
}

void placar(){
    glViewport(0, 0, 500, 700);
    glMatrixMode(GL_PROJECTION);//define a matriz de projecaoo 
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, 500, 0, 700, -1, 1);//define a projecao ortografica para desenhar o placar
    glMatrixMode(GL_MODELVIEW);//define a matriz de modelagem 
    glPushMatrix();
    glLoadIdentity();
    glDisable(GL_DEPTH_TEST);//para que o texto seja desenhado na frente de todos os objetos 3D
    glDisable(GL_LIGHTING);
    if(!perdeu && !ganhou){
        ImprimePlacar(500 - xplacar, 680);//imprime o placar no canto superior direito da tela
    }else{  
        
        ImprimePlacar(500 - xplacar, 350);//imprime o placar no centro da tela
    }

    glEnable(GL_DEPTH_TEST);//habilita o teste de profundidade novamente 
    glEnable(GL_LIGHTING);
    glMatrixMode(GL_PROJECTION);//define a matriz de projecao para desenhar o placar
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);//define a matriz de modelagem para desenhar o placar
    glPopMatrix();
    glViewport(0, 0, 500, 500); 
}



void renderScene(void)
{
    if (noite){
        glClearColor(0.00f, 0.00f, 0.03f, 1.0f);//de noite
    }else{
        glClearColor(0.31f, 0.51f, 0.71f, 1.0f);// de dia
    }          

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glClear(GL_COLOR_BUFFER_BIT);
    glClear(GL_DEPTH_BUFFER_BIT); // limpa o buffer de profundidade para que a próxima renderização comece com um buffer limpo.

    glViewport(0, 0, 500, 500);
    //projeção pespectiva
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(50.0,1.0,0.1,1500.0);//(fov, aspect, near, far)
    
    
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    PosicionaCamera();

    ConfiguraLuzes();
    DesenhaChaoExterno();
    DesenhaChao(tChao, 4);
    
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE);         
   
    glDepthFunc(GL_LEQUAL);             
    glDisable(GL_LIGHTING);             

    DesenhaChao(tLinhas, 1);         

    glEnable(GL_LIGHTING);
    glDepthFunc(GL_LESS);                 
    glDisable(GL_BLEND);
    

    for (int i = 0; i < listaT.size(); i++) {
        Tiro* tiro = listaT[i];
        if (tiro) tiro->Desenha();
    }
     
    for (int i = 0; i < listaI.size(); i++) {
        Tiro* tiro = listaI[i];
        if (tiro) tiro->Desenha();
       
    }
     personagem.Desenha();
    
     //linha tracejada
    
       
     glDisable(GL_LIGHTING); 
     glEnable(GL_LINE_STIPPLE);
     glLineStipple(2, 0x3F3F);
     glLineWidth(1.0f);
     glColor3f(0.0f, 0.0f, 0.0f);
   
     glBegin(GL_LINES);
        if(mlinha){
            glVertex3f(-ViewingWidth/2+10,-Height/2,0.5); 
            glVertex3f( ViewingWidth/2-10,-Height/2,0.5);
        }
        glVertex3f(-ViewingWidth/2+10,0.0,0.5); 
        glVertex3f( ViewingWidth/2-10,0.0,0.5);
        if(mlinha){
            glVertex3f(-ViewingWidth/2+10,Height/2,0.5); 
            glVertex3f( ViewingWidth/2-10,Height/2,0.5); 
        }
     glEnd();

     glEnable(GL_LIGHTING); 
     glDisable(GL_LINE_STIPPLE);
    

    for (int i = 0; i < listaB.size(); i++) {
        Barril* barril = listaB[i];
        if (barril) barril->Desenha();
    }

    
    // mira
    GLfloat p[3], d[3];
    personagem.GetPontaArma(p, d);

    Tiro invisivel(p[0], p[1], p[2],  d[0], d[1], d[2],  1, 1);// velocidade 1, raio 1

    for (int k = 0; k < 400; k++) {// distancia que o tiro invisivel percorrera
        invisivel.Move(0.05);

        if (!invisivel.Valido(Height/1.5, Width/2)) break;

        bool bateu = false;
        for (int i = 0; i < listaB.size(); i++) {
            if (listaB[i]->InimigoAtingido(&invisivel) || listaB[i]->Atingido(&invisivel)) {
                bateu = true;
                break;
            }
        }
        if (bateu) break;
    }

    
    GLfloat fx, fy;
    invisivel.GetPos(fx, fy);
    GLfloat fz = invisivel.GetZ();

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glColor3f(1, 0, 0);
    glPointSize(3);
    glBegin(GL_POINTS);
        glVertex3f(fx, fy, fz);
    glEnd();
    glEnable(GL_LIGHTING);
    glColor3f(1, 1, 1);
    TelaInimigo();
    DesenhaMinimapa();
    placar(); 
    glutSwapBuffers(); // Desenha the new frame of the game.

}

void lanterna(){
    GLfloat corLanterna[] = {1.0f, 1.0f, 0.90f, 1.0f};       
    glLightfv(GL_LIGHT1, GL_DIFFUSE,  corLanterna);
    glLightfv(GL_LIGHT1, GL_SPECULAR, corLanterna);   
    glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, 0.002f);     
    glLightf(GL_LIGHT1, GL_SPOT_EXPONENT, 7.0f);   
    glLightf(GL_LIGHT1, GL_SPOT_CUTOFF, 17.0f);            
        
}

void keyPress(unsigned char key, int x, int y)
{
    if(key == '1'){
        camera1 = true;
        camera2 = false;
        camera3 = false;
        
    }

    if(key == '2'){
        camera1 = false;
        camera2 = true;
        camera3 = false;
        
    }
    
    if(key == '3'){
        camera1 = false;
        camera2 = false;
        camera3 = true;
        
    }

    if(key == 'p'){//pausar barril
        if(pausaBarril){
            pausaBarril = false;
            desligaTiro = false;
        }else{
            pausaBarril = true;
            desligaTiro = true;
        }
    }

    if(key == 't'){//desliga tiro
        if(desligaTiro){
            desligaTiro = false;
        }else{
            desligaTiro = true;
        }
    }

    if(key == 'i'){
         if(ativaInimigo){
            ativaInimigo = false;
        }else{
            ativaInimigo = true;
        }
    }

    if((key == 'R')||(key == 'r')){
         reiniciar();
    }
    if(!perdeu){
        if((key == 'W')||(key == 'w')){
            
            keyStatus[(int)('w')] = 1; //Using keyStatus trick
        }

        if ((key == 'S')||(key == 's')){
            keyStatus[(int)('s')] = 1; //Using keyStatus trick
        }

        if((key == 'D')||(key == 'd')){
            keyStatus[(int)('d')] = 1; //Using keyStatus trick
            
        }

        if((key == 'A')||(key == 'a')){
            keyStatus[(int)('a')] = 1; //Using keyStatus trick
            
        }
    }
    if (key == 'n' || key == 'N') {
        noite = !noite;
    }

    if (key == '+' || key == '=') {
         zoom -= 10; 
         if (zoom < 50) {
            zoom = 50; 
         }
        }

    if (key == '-' || key == '_'){ 
        zoom += 10; 

        if (zoom > 1000){
            zoom = 1000;
        }  
    }
   
    if(key == 'l'){//linhas limitadoras
        if(mlinha){
            mlinha = false;
        }else{
            mlinha = true;
        }
    }

    glutPostRedisplay();
}

void keyup(unsigned char key, int x, int y)
{
    keyStatus[(int)(key)] = 0;
    glutPostRedisplay();
}

void ResetKeyStatus()
{
    int i;
    //Initialize keyStatus
    for(i = 0; i < 256; i++)
       keyStatus[i] = 0; 
}


void mouse(int button, int state, int x, int y){

   if(button == GLUT_LEFT_BUTTON && state == GLUT_DOWN){
      
      Tiro* t = personagem.Atira(velti);
      listaT.push_back(t);
        //printf("teste");
   }
   botaoDireito = false;
   if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
        botaoDireito = true;
        ultXCam = x;
        ultYCam = y;
    }
    glutPostRedisplay();
}

void motion(int x, int y){ 

    if (botaoDireito && camera3) {//mover o mouse com a camera3
        //printf("camera deveria girar");
        camY   += (x - ultXCam) * 0.5f;           
        camP += (y - ultYCam) * 0.5f;
        if (camP >  60){
            camP =  60;
        } 
                 
        if (camP < -60){
            camP = -60;
        }
         
        ultXCam = x;
        ultYCam = y;
        ultXArm = x;
        ultYArm = y;

    } else {
        //horizontal
        if(ultXArm < x){
            if(personagem.GetPosArm() >= -30){
                personagem.GiraArma(-INC_KEY*sensibilidade, tDiffence);
            }
            
            
        }else if(ultXArm > x){
            if(personagem.GetPosArm() <= 30){
                personagem.GiraArma(INC_KEY*sensibilidade, tDiffence);
            }
            
        }
        ultXArm = x;

        // vertical
        if (ultYArm < y) {
            personagem.GiraArmaVertical(-INC_KEY*sensibilidade);   
        } else if (ultYArm > y) {
            personagem.GiraArmaVertical(+INC_KEY*sensibilidade);
        }
        ultYArm = y;
    }
  
   
   glutPostRedisplay();
   
}


void init(void)
{
    ResetKeyStatus();
    lanterna();
    glEnable(GL_DEPTH_TEST); // Enable depth testing for z-culling
    // The color the windows will redraw. Its done to erase the previous frame.
    glClearColor(0.31f, 0.51f, 0.71f, 1.0f); // Black, no opacity(alpha).

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_NORMALIZE);          // por causa dos glScalef nos modelos
    glEnable(GL_COLOR_MATERIAL);     // o glColor continua valendo com a luz ligada
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
 
    //Carrega as meshes dos arquivos
    movIdle = modPersonagem.loadMeshAnim("blender/Rifle_Aiming_Idle/Untitled####.obj", 30);
    movMorre = modPersonagem.loadMeshAnim("blender/Dying/Untitled####.obj", 30);
    movGiraE = modPersonagem.loadMeshAnim("blender/Rifle_TurnE/Untitled####.obj", 30);
    movFrente = modPersonagem.loadMeshAnim("blender/Walk_Forward/Untitled####.obj", 30);
    idRifle = modRifle.loadMeshAnim("blender/gun/Untitled####.obj", 1);
    idBarril = modBarril.loadMeshAnim("blender/Barril/Untitled####.obj", 1);
    modBarril.loadTexture("blender/Barril/textura/textura.bmp");
    modRifle.loadTexture("blender/gun/textura/textura.bmp");

    inimAnda = modInimigo.loadMeshAnim("blender/Monstro_Walk/Untitled####.obj", 30); 
    inimDanca = modInimigo.loadMeshAnim("blender/Monstro_Danca/Untitled####.obj", 50);  
    modInimigo.loadTexture("blender/texture_monstro/textura.bmp");
    
    Barril::SetModeloInimigo(&modInimigo, inimAnda, &modRifle, idRifle);
    Barril::SetModelo(&modBarril, idBarril);
    
    personagem.SetModelo(&modPersonagem, movIdle, 10);
    personagem.SetAnim(movIdle, true, 1);
    personagem.SetRifle(&modRifle, idRifle, 0.4, 0.05);
    personagem.SetPontosArma( 3099, 3099
    );
    tChao = CarregaTextura("blender/textura_rua/chao.bmp"); 
    tLinhas = CarregaTextura("blender/textura_rua/linhas.bmp"); 
    tFora = CarregaTextura("blender/textura_rua/fora.bmp"); 
   //#blender/Walk_Forward/Untitled####.obj
   //#blender/Walk_Forward/Untitled####.obj
    
    modPersonagem.loadTexture("blender/textures/Ch20_1001_Diffuse.bmp");
     
}

void idle(void)
{
    
    double inc = INC_KEYIDLE;
    
    GLdouble cTime = glutGet(GLUT_ELAPSED_TIME);
    tDiffence = (cTime - pTime)/1000.0;
    pTime = cTime;
    if (tDiffence > 0.1) tDiffence = 0.1;

    
    //Treat keyPress
    if(keyStatus[(int)('s')])
    {
        personagem.MoveEmX(-inc, ViewingWidth/2, ViewingHeight/2,tDiffence);
        
    }

    if(keyStatus[(int)('w')])
    {
        personagem.MoveEmX(inc, ViewingWidth/2, ViewingHeight/2,tDiffence);  
          
    }

    if(keyStatus[(int)('a')])
    {
        personagem.RodaBraco1(+INC_KEY, tDiffence);
    }

    if(keyStatus[(int)('d')])
    {
        personagem.RodaBraco1(-INC_KEY, tDiffence);
    }


    if (perdeu){
        adcenIni = -8;
        personagem.SetAnim(movMorre, false, 1);

    } else if (keyStatus['w']){
        personagem.SetAnim(movFrente, true, 1);
    }else if (keyStatus['s']){
        personagem.SetAnim(movFrente, true, -1);
    } else if (keyStatus['a']){
        personagem.SetAnim(movGiraE, true, 1);
    }else if (keyStatus['d']) {
         personagem.SetAnim(movGiraE, true, -1);
    }else{
          personagem.SetAnim(movIdle, true, 1);
    }                      

    personagem.AtualizaAnim(tDiffence);

   //Tiro anda e se esta fora de alcance
   for (int i = 0; i < listaT.size(); i++) {
            Tiro* tiro = listaT[i];
                tiro->Move(tDiffence);
            
            if (!tiro->Valido(Height/1.5, Width/2)) {
                delete tiro;
                listaT.erase(listaT.begin() + i);
                i--; 
            }
        }
    
    //Tiro anda e se esta fora de alcance inimigo
   for (int i = 0; i < listaI.size(); i++) {
           Tiro* tiro = listaI[i];
           tiro->Move(tDiffence);
           GLfloat tx,ty;

           tiro->GetPos(tx,ty);
           GLfloat tz = tiro->GetZ();

           if (personagem.Atingido(tx, ty, tz)) {
                perdeu = true;
                //printf("MORREU: tiro inimigo em (%.1f %.1f %.1f)\n", tx, ty, tz);
                delete tiro;
                listaI.erase(listaI.begin() + i);
                i--;
                continue;
           }


            if (!tiro->Valido(Height/2, Width/2)) {
               delete tiro;
               listaI.erase(listaI.begin() + i);
               i--; 
        }
       }
      
       
    //barril
      if (qtdBarril) {
            
            bool criar = (ultimobarril == nullptr);

            if(!criar){//distancia de um barril para outro
                GLfloat xb, yb;
                ultimobarril->GetPos(xb, yb);
                criar = (yb < Height/2 - distProxBarril);
            }
            
            if(criar){
            
                 GLfloat l2 = (Width-2*largurab);
                 GLfloat l = (-Width/2+largurab) + rand() % (int)l2;


                 bool ativaIni = std::bernoulli_distribution(0.5)(gen);////////////////50/50
                 if(ativaInimigo){//ativar pelo botao
                    ativaIni = true;
                 } 

                 Barril* barril = new Barril(l, Height/2+100, 180, ativaIni, raioIg, frequencia, gvIng, alturab, largurab, numTirob, velbarrilb);////////////
                 barril->SetRaio(raioIg);
                 listaB.push_back(barril);

                 ultimobarril = barril;
                 distProxBarril = (int)(alturab) + rand() % (int)(alturab);
            }
      } 
      
      
    for (int i = 0; i < listaB.size(); i++) {
        Barril* barril = listaB[i];

        if(perdeu){
            barril->SetAnimacaoInimigo(inimDanca);
        }

        if (perdeu) {
            barril->AtualizaAnimInimigo(tDiffence);

        } else if(!pausaBarril){
            barril->Move(tDiffence);
        }
        
        if(barril->IsInimigoAtivo()){
            barril->Mirar(&personagem, tDiffence);
                if(!desligaTiro && !perdeu){
                barril->GetAtirar();//possibilidade de atira
           
                
                if(barril->IsInimigoAtira()){
                   
                    Tiro* t = barril->AtiraInimigo(velti);
                    listaI.push_back(t);
                    barril->SetInimigoAtira(false);
                }
            }
        }
        
         //Trata o tiro (soh permite um tiro por vez)
        
        for (int j = 0; j < listaT.size(); j++) {
            Tiro* tiro = listaT[j];

            if (barril->InimigoAtingido(tiro)) {      // inimigo primeiro
                barril->SetInimigoAtivo(false);
                delete tiro;
                listaT.erase(listaT.begin() + j);
                j--;
                continue;
            }
            if (barril->Atingido(tiro)) {              // depois o barril
                barril->DiminuiVida(1);
                delete tiro;
                listaT.erase(listaT.begin() + j);
                j--;
                continue;
            }
        }

        if (barril->AtingiPers(&personagem)) {
              barril->DiminuiVida(3);
              if(!ganhou){
                perdeu = true;
              }

        }

        if (!barril->Valido(Height*2) || barril->GetVida() <= 0) {
            
              if((barril->GetVida() <= 0)&&(!perdeu)&&(!ganhou)){
                  atingido++;
                  qtdAcerto--;
                  if(qtdAcerto == 0){
                    qtdBarril = false;
                    ganhou = true;
                  }
              }
             if (barril == ultimobarril){
                ultimobarril = nullptr;
             }
             barril->DeletaInimigo();
             delete barril;
             listaB.erase(listaB.begin() + i);
             i--;
        }
    }
    
    //Control animation
    if (animate){
        static int dir = 1;
        if (personagem.ObtemX() > (ViewingWidth/2)){
            dir *= -1;
        }
        else if (personagem.ObtemX() < -(ViewingWidth/2)){
            dir *= -1;
        }
     
    }
    
    glutPostRedisplay();

}

 


int main(int argc, char *argv[])
{
    
    TiXmlDocument doc("configuracoes.xml");

    if (!doc.LoadFile()) {
        exit(EXIT_FAILURE);
    }

    TiXmlElement* raiz = doc.RootElement();

    if (raiz == nullptr) {
       
        exit(EXIT_FAILURE);
    }

    TiXmlElement* jogador = raiz->FirstChildElement("jogador");

    if (jogador == nullptr) {
        
        exit(EXIT_FAILURE);
    }

    const char* raioCabeca = jogador->Attribute("raioCabeca");

    if (raioCabeca == nullptr) {
       
        exit(EXIT_FAILURE);
    }

    const char* velocidade = jogador->Attribute("velocidade");
    const char* sensibilidadeTxt = jogador->Attribute("sensibilidade");
    if (sensibilidadeTxt != nullptr) {
        sensibilidade = static_cast<GLfloat>(std::atof(sensibilidadeTxt));
    }
    if (sensibilidade <= 0) {
        sensibilidade = 0.9f;
        //printf("Valor de sensibilidade inválido. Usando valor padrão: %.2f\n", sensibilidade);
    }

    GLfloat rcp = (static_cast<GLfloat>(std::atoi(raioCabeca)));
    GLfloat vp = (static_cast<GLfloat>(std::atof(velocidade)));
    personagem.SetRaio(rcp);
    personagem.SetgVel(vp);

    TiXmlElement* arena = raiz->FirstChildElement("arena");
    TiXmlElement* inimigo = raiz->FirstChildElement("inimigo");
    TiXmlElement* barril = raiz->FirstChildElement("barril");
    if(!arena)
    {
        
        return 1;
    }
    const char* alturaTxt = arena->Attribute("altura");
    const char* larguraTxt = arena->Attribute("largura");
  

    const char* raioIng = inimigo->Attribute("raioCabeca");
    const char* tps = inimigo->Attribute("tirosPorSegundo");
    const char* velocidadeIg = inimigo->Attribute("velocidade");
    const char* veloT = inimigo->Attribute("velocidadeTiro");
    raioIg = (static_cast<GLfloat>(std::atoi(raioIng)));//raio inimigo
    frequencia = (static_cast<GLfloat>(std::atoi(tps)));//raio inimigo
    gvIng = (static_cast<GLfloat>(std::atof(velocidadeIg)));//raio inimigo
    velti =(static_cast<GLfloat>(std::atof(veloT)));//raio inimigo

    const char* altura = barril->Attribute("altura");
    const char* largura = barril->Attribute("largura");
    const char* numTiro = barril->Attribute("numeroTiros");
    const char* nparaGanhar = barril->Attribute("nParaGanhar");
    const char* velbarril = barril->Attribute("velocidade");

    alturab = (static_cast<GLfloat>(std::atoi(altura)));
    largurab = (static_cast<GLfloat>(std::atoi(largura)))/2;
    numTirob = (static_cast<GLfloat>(std::atoi(numTiro)));
    nparaGanharb =(static_cast<int>(std::atoi(nparaGanhar)));
    velbarrilb =(static_cast<GLfloat>(std::atof(velbarril)));
    qtdAcerto = nparaGanharb;
    
    
    Height = (static_cast<int>(std::atoi(alturaTxt)));
    Width = (static_cast<int>(std::atoi(larguraTxt)));
    ViewingHeight = Height;
    ViewingWidth = Width;
   
    
    personagem.SetY((-Height/2)+rcp);
    personagem.SetPernad(rcp);
    personagem.SetPernaE(rcp);
   

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    //glut_depth para o buffer de profundidade, que é usado para determinar quais objetos estão na frente de outros.
    // Create the window.
    glutInitWindowSize(500, 700);
    glutInitWindowPosition(0,0);
    glutCreateWindow("Trabalho 3D");
   
    // Define callbacks.
    glutDisplayFunc(renderScene);
    glutKeyboardFunc(keyPress);
    glutIdleFunc(idle);
    glutKeyboardUpFunc(keyup);
    glutMouseFunc(mouse);
    glutPassiveMotionFunc(motion); 
    glutMotionFunc(motion);
    glutIgnoreKeyRepeat(1);

    init();
    pTime = glutGet(GLUT_ELAPSED_TIME);
    
    glutMainLoop();
 
    return 0;
}
