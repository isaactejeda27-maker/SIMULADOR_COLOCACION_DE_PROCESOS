// main_memoria.cpp - Banco de pruebas SOLO para el panel de memoria
//
//   ESPACIO = avanzar un ciclo     A = automatico (si/no)
//   M = cambiar mejor/peor ajuste  R = reiniciar        ESC = salir
//
// Este main no forma parte del programa final: sirve para probar el panel con
// datos reales (Memoria, Generador y Round Robin de Modulos.hpp) sin esperar a los demas.


#include <SFML/Graphics.hpp>

#include <iostream>
#include <optional>
#include <string>

#include "modulos.hpp"
#include "PanelMemoria.hpp"

struct Prueba
{
    Memoria mem{4096, Metodo::MEJOR_AJUSTE, 32};
    PlanificadorRR rr{2};
    GeneradorProcesos gen{1024, 10, 32, 7u};
    int ciclo = 0;

    void paso()
    {
        ciclo++;

        PCB listo = gen.verListo();
        bool entro = mem.asignar(listo.id, listo.tamanio, listo.cuanto);
        if (!entro)
        {
            mem.condensar();
            entro = mem.asignar(listo.id, listo.tamanio, listo.cuanto);
        }
        if (entro)
        {
            rr.agregar(listo);
            gen.tomarListo();
        }

        // Round Robin atiende un proceso
        if (!rr.vacia())
        {
            Turno t = rr.atender();
            mem.actualizarcuanto(t.antes.id, t.consumido);
            if (t.termino)
            {
                mem.liberar(t.despues.id);
                mem.condensar();
            }
        }
    }
};

int main()
{
    sf::Font fuente;
    if (!fuente.openFromFile("C:/Windows/Fonts/segoeui.ttf") &&
        !fuente.openFromFile("C:/Windows/Fonts/arial.ttf"))
    {
        std::cerr << "No se pudo cargar ninguna fuente.\n";
        return 1;
    }

    const unsigned ANCHO = 420, ALTO = 720;
    sf::RenderWindow ventana(sf::VideoMode({ANCHO, ALTO}), "Prueba - Panel de memoria");
    ventana.setFramerateLimit(60);

    PanelMemoria panel(fuente);
    Prueba prueba;
    bool automatico = false;
    sf::Clock reloj;

    auto actualizarTitulo = [&]()
    {
        std::string t = "Memoria | ";
        t += (prueba.mem.getTipo() == Metodo::MEJOR_AJUSTE) ? "Mejor ajuste" : "Peor ajuste";
        t += " | ciclo " + std::to_string(prueba.ciclo);
        t += automatico ? " | AUTO" : " | pausa";
        t += "   (ESPACIO=ciclo A=auto M=algoritmo R=reiniciar)";
        ventana.setTitle(t);
    };
    actualizarTitulo();

    while (ventana.isOpen())
    {
        while (const std::optional evento = ventana.pollEvent())
        {
            if (evento->is<sf::Event::Closed>())
            {
                ventana.close();
            }
            else if (const auto* tecla = evento->getIf<sf::Event::KeyPressed>())
            {
                if (tecla->code == sf::Keyboard::Key::Escape) ventana.close();
                else if (tecla->code == sf::Keyboard::Key::Space) prueba.paso();
                else if (tecla->code == sf::Keyboard::Key::A) automatico = !automatico;
                else if (tecla->code == sf::Keyboard::Key::M)
                {
                    bool eraMejor = (prueba.mem.getTipo() == Metodo::MEJOR_AJUSTE);
                    prueba.mem.setTipo(eraMejor ? Metodo::PEOR_AJUSTE : Metodo::MEJOR_AJUSTE);
                }
                else if (tecla->code == sf::Keyboard::Key::R)
                {
                    Metodo actual = prueba.mem.getTipo();
                    prueba = Prueba();
                    prueba.mem.setTipo(actual);
                }
                actualizarTitulo();
            }
        }

        if (automatico && reloj.getElapsedTime().asSeconds() >= 0.5f)
        {
            prueba.paso();
            reloj.restart();
            actualizarTitulo();
        }

        ventana.clear(sf::Color(10, 20, 45));  // azul oscuro
        panel.dibujar(ventana, prueba.mem.getBloques(), 0.f, 0.f, float(ANCHO), float(ALTO));
        ventana.display();
    }
    return 0;
}

