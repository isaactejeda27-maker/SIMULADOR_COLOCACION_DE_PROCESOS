
//  Teclas:  Flecha derecha / izquierda = cambiar de ciclo de ejemplo
//           A = alternar mejor / peor ajuste (cambia la nota de "Entrando")
//           Esc = salir
#include <SFML/Graphics.hpp>

#include <iostream>
#include <optional>
#include <string>
#include <vector>

#include "PanelProcesos.hpp"

using ui::Tarjeta;

// Cuatro ciclos de ejemplo 
static std::vector<ui::DatosPanel> crearCiclosDeEjemplo() {
    std::vector<ui::DatosPanel> v;

    ui::DatosPanel c27;                                   // solo entra un proceso
    c27.ciclo = 27;
    c27.enEspera = Tarjeta{9, 150, 6};
    c27.entra = Tarjeta{8, 200, 4};
    c27.huecoDestino = Tarjeta{0, 260, 0};
    v.push_back(c27);

    ui::DatosPanel c28;                                   // entra, se descarga y se condensa
    c28.ciclo = 28;
    c28.enEspera = Tarjeta{10, 220, 3};
    c28.entra = Tarjeta{9, 150, 6};
    c28.huecoDestino = Tarjeta{0, 2560, 0};
    c28.descargado = Tarjeta{1, 300, 0};
    c28.huecosUnidos = {Tarjeta{0, 300, 0}, Tarjeta{0, 96, 0}};
    c28.huecoResultante = Tarjeta{0, 396, 0};
    v.push_back(c28);

    ui::DatosPanel c29;                                   // el siguiente proceso es grande
    c29.ciclo = 29;
    c29.enEspera = Tarjeta{11, 3000, 5};
    c29.entra = Tarjeta{10, 220, 3};
    c29.huecoDestino = Tarjeta{0, 396, 0};
    v.push_back(c29);

    ui::DatosPanel c30;                                   // sigue esperando, y se unen 3 huecos
    c30.ciclo = 30;
    c30.enEspera = Tarjeta{11, 3000, 5};                  // mismo id: espera 1 ciclo
    c30.descargado = Tarjeta{5, 500, 0};
    c30.huecosUnidos = {Tarjeta{0, 176, 0}, Tarjeta{0, 500, 0}, Tarjeta{0, 340, 0}};
    c30.huecoResultante = Tarjeta{0, 1016, 0};
    v.push_back(c30);

    return v;
}

int main() {
    ui::PanelProcesos panel;
    if (!panel.cargarFuente()) {
        std::cerr << "No se encontro ninguna fuente. Copia un .ttf como fuente.ttf junto al .exe.\n";
        return 1;
    }
    panel.setPosicion({20.f, 20.f});

    std::vector<ui::DatosPanel> ciclos = crearCiclosDeEjemplo();
    std::size_t actual = 0;
    ui::Ajuste ajuste = ui::Ajuste::Mejor;

    auto mostrar = [&]() {
        ui::DatosPanel d = ciclos[actual];
        d.ajuste = ajuste;
        panel.actualizar(d);
    };
    mostrar();

    sf::RenderWindow ventana(sf::VideoMode({560, 330}), "Panel Procesos - demo");
    ventana.setFramerateLimit(60);

    sf::Text ayuda(panel.fuente(), "Izq/Der: cambiar ciclo    A: mejor/peor ajuste    Esc: salir", 13);
    ayuda.setFillColor(sf::Color(0x8F, 0xA9, 0xD3));
    ayuda.setPosition({20.f, 20.f + ui::PanelProcesos::ALTO + 16.f});

    while (ventana.isOpen()) {
        while (const std::optional evento = ventana.pollEvent()) {
            if (evento->is<sf::Event::Closed>()) {
                ventana.close();
            } else if (const auto* tecla = evento->getIf<sf::Event::KeyPressed>()) {
                if (tecla->code == sf::Keyboard::Key::Escape) {
                    ventana.close();
                } else if (tecla->code == sf::Keyboard::Key::Right && actual + 1 < ciclos.size()) {
                    actual++;
                    mostrar();
                } else if (tecla->code == sf::Keyboard::Key::Left && actual > 0) {
                    actual--;
                    mostrar();
                } else if (tecla->code == sf::Keyboard::Key::A) {
                    ajuste = (ajuste == ui::Ajuste::Mejor) ? ui::Ajuste::Peor : ui::Ajuste::Mejor;
                    mostrar();
                }
            }
        }

        ventana.clear(sf::Color(0x0A, 0x16, 0x28));
        panel.dibujar(ventana);
        ventana.draw(ayuda);
        ventana.display();
    }
    return 0;
}
