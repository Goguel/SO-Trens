#include "trem.h"
#include <QtCore>

//Construtor
Trem::Trem(int ID, int x, int y, QMutex *mutex){
    this->ID = ID;
    this->x = x;
    this->y = y;
    velocidade = 100;
    this->mutex = mutex;
}

//Função a ser executada após executar trem->START
void Trem::run(){
    while(true){
        // A variável 'velocidade' agora é o valor do slider (0-200)
        // Se a velocidade for 0, o trem "para" (o 'if' falha)
        if (velocidade > 0) { 
            switch(ID){
            case 1:     //Trem 1
                // 1. Ponto de Espera (300, 30) - 30px de buffer
                if (x == 300 && y == 30) {
                    mutex->lock();   // Pede o lock em 300
                    x += 10;         // Começa a se mover (para 310)
                }
                // 2. Zona de Buffer (310, 30) e (320, 30)
                else if (y == 30 && (x == 310 || x == 320)) {
                    x += 10;         // Move para 320, depois 330 (Entrada RC)
                }
                // 3. Ponto de Saída (330, 150)
                else if (x == 330 && y == 150) {
                    x -= 10;         // Sai da RC (move para 320, 150)
                    mutex->unlock(); // Libera o lock DEPOIS de sair
                }
                // 4. Movimento Normal
                else if (y == 30 && x < 300) // Movendo para o Ponto de Espera
                    x += 10;
                else if (x == 330 && y < 150) // DENTRO da RC (descendo)
                    y += 10;
                else if (x > 60 && y == 150) // Movendo para a esquerda (longe da RC)
                    x -= 10;
                else // (60, y) - Movendo para cima (longe da RC)
                    y -= 10;
                
                emit updateGUI(ID, x,y);
                break;
            case 2: //Trem 2
                // 1. Ponto de Espera (360, 150) - 30px de buffer
                if (x == 360 && y == 150) {
                    mutex->lock();   // Pede o lock em 360
                    x -= 10;         // Começa a se mover (para 350)
                }
                // 2. Zona de Buffer (350, 150) e (340, 150)
                else if (y == 150 && (x == 350 || x == 340)) {
                    x -= 10;         // Move para 340, depois 330 (Entrada RC)
                }
                // 3. Ponto de Saída (330, 30)
                else if (x == 330 && y == 30) {
                    x += 10;         // Sai da RC (move para 340, 30)
                    mutex->unlock(); // Libera o lock DEPOIS de sair
                }
                // 4. Movimento Normal
                else if (y == 30 && x < 600) // Movendo para a direita (longe da RC)
                    x += 10;
                else if (x == 600 && y < 150) // Movendo para baixo (longe da RC)
                    y += 10;
                else if (x > 360 && y == 150) // Movendo para o Ponto de Espera
                    x -= 10;
                else // DENTRO da RC (330, y) - Movendo para cima
                    y -= 10;
                
                emit updateGUI(ID, x,y);
                break;
            default:
                break;
            }
        }
        // Mapeia o slider (0-200) para o msleep
        // Slider 0 (Parado) -> msleep(201) [if falha]
        // Slider 1 (Min)    -> msleep(200)
        // Slider 100 (Mid)  -> msleep(101)
        // Slider 200 (Max)  -> msleep(1)
        msleep(201 - velocidade);
    }
}

void Trem::setVelocidade(int v){
    this->velocidade = v;
}




