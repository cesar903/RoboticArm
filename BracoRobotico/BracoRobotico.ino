#include <Servo.h>

// === Servos Braço A ===
Servo baseA, ombroA, cotoveloA, garraA;

// === Servos Braço B ===
Servo baseB, ombroB, cotoveloB, garraB;

// Guardar posição atual dos servos
int posBaseA = 90, posOmbroA = 130, posCotoveloA = 10, posGarraA = 20;
int posBaseB = 90, posOmbroB = 130, posCotoveloB = 70, posGarraB = 100;

// Função para mover suavemente
void moverSuave(Servo &servo, int &posAtual, int posFinal, int passo = 1, int tempo = 15) {
  if (posAtual < posFinal) {
    for (int pos = posAtual; pos <= posFinal; pos += passo) {
      servo.write(pos);
      delay(tempo);
    }
  } else {
    for (int pos = posAtual; pos >= posFinal; pos -= passo) {
      servo.write(pos);
      delay(tempo);
    }
  }
  posAtual = posFinal; // Atualiza posição
}

void setup() {
  // Anexe cada servo à sua porta
  baseA.attach(2);
  ombroA.attach(3);
  cotoveloA.attach(4);
  garraA.attach(5);

  baseB.attach(6);
  ombroB.attach(8);
  cotoveloB.attach(7);
  garraB.attach(9);

  // Posições iniciais
  posicaoInicial();
  delay(2000);

  
}

void loop() {
  pegaComA();
  entregaParaB();
  levaComB();
  retornaInicio();
}

// === Funções de Movimento ===

// Posições iniciais
void posicaoInicial() {
  moverSuave(baseA, posBaseA, 90); 
  moverSuave(ombroA, posOmbroA, 130); 
  moverSuave(cotoveloA, posCotoveloA, 10);
  moverSuave(garraA, posGarraA, 30); //180 garra aberta

  moverSuave(baseB, posBaseB, 90); 
  moverSuave(ombroB, posOmbroB, 100); 
  moverSuave(cotoveloB, posCotoveloB, 70); 
  moverSuave(garraB, posGarraB, 100);
}

// 1. Braço A pega objeto
void pegaComA() {
   moverSuave(baseA, posBaseA, 60);
   moverSuave(ombroA, posOmbroA, 170); //180 vai pra frente, 0 vai pra tras
   moverSuave(cotoveloA, posCotoveloA, 35); //180 vai pra frente, 0 vai pra tras
   moverSuave(garraA, posGarraA, 0);   //180 garra aberta
 }


// 2. Braço A entrega para B
void entregaParaB() {
  moverSuave(cotoveloA, posCotoveloA, 0); 
  moverSuave(baseA, posBaseA, 0); 
  moverSuave(baseB, posBaseB, 130); //esse
  moverSuave(ombroB, posOmbroB, 126); //esse
  moverSuave(cotoveloB, posCotoveloB, 90);
  moverSuave(garraB, posGarraB, 70); // B pega
  moverSuave(garraA, posGarraA, 30); // abre  
  moverSuave(ombroA, posOmbroA, 100); 
  
}

// // 3. Braço B leva até local X
void levaComB() {
  moverSuave(baseB, posBaseB, 85);
  moverSuave(cotoveloB, posCotoveloB, 90);
  moverSuave(ombroB, posOmbroB, 150); 
  moverSuave(garraB, posGarraB, 100);
  delay(1000);
}

// // 4. Volta posição inicial
void retornaInicio() {
  posicaoInicial();
}
