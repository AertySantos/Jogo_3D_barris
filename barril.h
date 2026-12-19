#ifndef BARRIL_H
#define	BARRIL_H
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include "objloader.h"
#include "personagem.h"



class Barril {
    GLfloat gXInit; 
    GLfloat gYInit; 
    GLfloat gX; 
    GLfloat gY; 
    GLfloat gDirectionAng;
    GLfloat gVel;
    GLfloat altura; 
    GLfloat largura;
    Personagem* inimigo;
    int vida = 3;
    bool inimigoAtivo;
    bool inimigoAtira;
    GLfloat frequencia;
    GLfloat tempoDecorrido;
    GLfloat inicio;
    GLfloat raio;
    GLfloat velT;
    GLfloat iv;//velocidade inimigo
    int numTiros;
    static meshes* modelo;
    static int idModelo;
    static GLfloat minX, maxX, minY, maxY, minZ, maxZ;  
    GLfloat anguloRolagem = 0;
    static meshes* modeloInimigo;
    static int animInimigo;

    static meshes* modRifle;
    static int idRifle;

private:
    void DesenhaCirc(GLint radius, GLfloat R, GLfloat G, GLfloat B);
    void DesenhaBarril(GLfloat x, GLfloat y);
    void DesenhaRect(GLint width, GLint height,  GLfloat R, GLfloat G, GLfloat B);
    void ImprimePlacar(GLfloat x, GLfloat y);
    void ImprimeInimigo(GLfloat x, GLfloat y);
    
public:
    Barril(GLfloat x, GLfloat y, GLfloat directionAng, bool ativo, GLfloat r, GLfloat f, GLfloat gv,GLfloat at, GLfloat lg, GLfloat nt, GLfloat vb){
        gXInit = x; 
        gYInit = y; 
        gX = x; 
        gY = y; 
        gDirectionAng = directionAng; 
        gVel = vb;
        altura = at; 
        largura = lg;
        inimigo = new Personagem(0, altura/2.0f, 180, 0.502, 0.392, 0.635, r, gv); 
        inimigoAtivo = ativo;
        inimigoAtira = false;
        frequencia = 1000/f;
        tempoDecorrido = 0;
        inicio = glutGet(GLUT_ELAPSED_TIME);
        vida = nt;
        iv = gv;
        inimigo->SetZBase(altura);
       
        
                 
        if (modeloInimigo) {
            inimigo->SetModelo(modeloInimigo, animInimigo, 10);
            inimigo->SetAnim(animInimigo, true, -1);
            inimigo->SetRArma(1); 
            inimigo->SetRifle(modRifle, idRifle, 0.5, -0.04);
            inimigo->SetPontosArma( 533, 533);                    
        }
        
        
    };
    static void SetModelo(meshes* m, int id);
    void Desenha(){ 
        DesenhaBarril(gX, gY);
    };
    void Move(GLfloat tempo);
    bool Valido(GLfloat h);
    void GetPos(GLfloat &xOut, GLfloat &yOut){
        xOut = gX;
        yOut = gY;
    };
    
    bool InimigoAtingido(Tiro* tiro);
    
    int GetVida(){
        return vida;
    };

    void SetVida(int v) {
        vida = v;
    };

    void SetInimigoAtivo(bool ativo) {
        inimigoAtivo = ativo;
    };

    bool IsInimigoAtivo() {
        return inimigoAtivo;
    }

    void SetInimigoAtira(bool atira) {
        inimigoAtira = atira;
    };

    bool IsInimigoAtira() {
        return inimigoAtira;
    }

    void SetgVel(GLfloat vel) {
        gVel = vel;
    }
    
    GLfloat GetgVel() {
        return gVel;
    }
    void DeletaInimigo()
    {
        delete inimigo;
        inimigo = nullptr;
    }
    void DiminuiVida(int v);
    bool Atingido(Tiro *tiro);
    bool AtingiPers(Personagem *personagem);
    void Mirar(Personagem *personagem, GLfloat tp);
    GLfloat linhaMira(GLfloat x, GLfloat y, GLfloat tp);
    void GetAtirar();
    void SetRaio(GLfloat r){
        inimigo->SetRaio(r);
    };
    GLfloat GetInimigoX(){ 
        return gX; 
    };
    static void SetModeloInimigo(meshes* m, int anim, meshes* a, int idr){ 
        modeloInimigo = m; 
        animInimigo = anim; 
        modRifle = a;
        idRifle = idr;

    };
    bool InimigoVivo(){
        if(inimigo != nullptr){
            return true;
        }
        return false;
    };
    void SetAnimacaoInimigo(int anim){ 
        if (inimigo) {
            inimigo->SetAnim(anim, true, 1);
        } 
    };
    GLfloat GetOlho();
    void GetCaixa(GLfloat mn[3], GLfloat mx[3]){
        mn[0] = gX - largura;  
        mn[1] = gY;            
        mn[2] = 0;             
        mx[0] = gX + largura;
        mx[1] = gY + altura;
        mx[2] = altura;
    };
    
    void AtualizaAnimInimigo(GLfloat tempo){
        if (inimigo) {
            inimigo->AtualizaAnim(tempo); 
        }
    };
    GLfloat GetInimigoY(){ 
        return gY + altura / 2.0f; 
    };
    GLfloat GetRaioColisao(){ 
        return 0.15f * inimigo->GetAltura(); 
    };  

    Tiro* AtiraInimigo(GLfloat v);
};

#endif	

