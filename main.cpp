#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <thread> // Para pausar el tiempo
#include <chrono> // Para definir segundos

using namespace std;

//JUEGO BASADO EN TEXTO
//El programa consiste en un simulador de combate por turnos entre dos entidades(Jugador y Enemigo).

//Clase Base
class Personaje {
protected: 
//Son privadas para cumplir con el Encapsulamiento, evitando que se modifiquen externamente sin control.
    string nombre;
    int vida;
    int fuerza;

public:
    // Constructor: Inicializa el objeto
    Personaje(string _nombre, int _vida, int _fuerza)
        : nombre(_nombre), vida(_vida), fuerza(_fuerza) {
    }

    // Metodo: Lógica de ataque
    virtual void atacar(Personaje& objetivo) {
        //El uso de & es vital porque estamos pasando el objeto real para restarle vida, no una copia (punteros).
        cout << nombre << " ataca a " << objetivo.getNombre() << "!" << endl;
        objetivo.recibirDanio(fuerza);
    }

    void recibirDanio(int danio) {
        vida -= danio;
        if (vida < 0) vida = 0;
        cout << nombre << " ha recibido " << danio << " de danio. Vida restante: " << vida << endl;
    }

    // Getters
    string getNombre() { return nombre; }
    int getVida() { return vida; }
};

// --- LOGICA DEL JUEGO ---
int main() {
    srand(time(NULL));

    // Creación de Objetos
    Personaje jugador("Heroe", 100, 20);
    Personaje enemigo("Monstruo", 80, 15);

    cout << "--- INICIO DEL DUELO ---" << endl;

    //Se utiliza un ciclo while que mantiene el juego activo mientras ambos tengan vida, donde los turnos se alternan hasta que una condición de victoria se cumple.
    while (jugador.getVida() > 0 && enemigo.getVida() > 0) {
        //Turno del Jugador
        jugador.atacar(enemigo);
        this_thread::sleep_for(chrono::seconds(1));
        if (enemigo.getVida() <= 0) break;

        //Turno del Enemigo
        enemigo.atacar(jugador);
        this_thread::sleep_for(chrono::seconds(1));
        cout << "-----------------------" << endl;
    }

    if (jugador.getVida() > 0) {
        cout << "Has ganado la batalla" << endl;
    }
    else {
        cout << "Has sido derrotado..." << endl;
    }

    return 0;
}