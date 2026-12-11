#pragma once

#include <SFML/Graphics.hpp>

#include <atomic>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <optional>
#include <sstream>
#include <string>
#include <thread>

struct DatosVentana{

    std::string metodo = "-";
    int memKB = 0;
    int quantum = 0;
    int tamMax = 0;
    int cuantoMax = 0;

    int ciclos = 0;
    int admitidos = 0;
    int terminados = 0;
    int ciclosEspera = 0;
    double sumaOcupacion = 0.0;
    long long sumaAtencion = 0;
};

namespace vsfml{

    constexpr unsigned int ANCHO = 420;
    constexpr unsigned int ALTO  = 608;

    constexpr float MARGEN     = 12.f;
    constexpr float ANCHO_CONT = 396.f;   
    constexpr float ALTO_BARRA = 34.f;
    constexpr float ALTO_FILA  = 24.f;
    constexpr float RELLENO    = 8.f;
    constexpr float ESPACIO    = 10.f;

    constexpr int FILAS_CONFIG = 5;
    constexpr int FILAS_RESULT = 8;

    constexpr float Y_BARRA_CONFIG   = MARGEN;
    constexpr float Y_CAJA_CONFIG    = Y_BARRA_CONFIG + ALTO_BARRA;
    constexpr float ALTO_CAJA_CONFIG = FILAS_CONFIG * ALTO_FILA + 2 * RELLENO;

    constexpr float Y_BARRA_CICLO    = Y_CAJA_CONFIG + ALTO_CAJA_CONFIG + ESPACIO;
    constexpr float Y_CAJA_RESULT    = Y_BARRA_CICLO + ALTO_BARRA;
    constexpr float ALTO_CAJA_RESULT = FILAS_RESULT * ALTO_FILA + 2 * RELLENO;

    constexpr float Y_BARRA_PANEL    = Y_CAJA_RESULT + ALTO_CAJA_RESULT + ESPACIO;
    constexpr float Y_CAJA_VEL       = Y_BARRA_PANEL + ALTO_BARRA;
    constexpr float ALTO_CAJA_VEL    = 118.f;

    constexpr float BTN_ANCHO  = 60.f;
    constexpr float BTN_ALTO   = 44.f;
    constexpr float SEPARACION = 90.f;
    constexpr float CENTRO_X   = MARGEN + ANCHO_CONT / 2.f;
    constexpr float BTN_Y      = Y_CAJA_VEL + ALTO_CAJA_VEL - 16.f - BTN_ALTO;
    constexpr float BTN_MENOS_X = CENTRO_X - SEPARACION / 2.f - BTN_ANCHO;
    constexpr float BTN_MAS_X   = CENTRO_X + SEPARACION / 2.f;

    enum class Alin { Izq, Cen, Der };

    inline bool dentro(float px, float py, float x, float y, float w, float h)
    {
        return px >= x && px <= x + w && py >= y && py <= y + h;
    }

    inline std::string num(double v, int decimales)
    {
        std::ostringstream ss;
        ss << std::fixed << std::setprecision(decimales) << v;
        return ss.str();
    }

    inline void ajustarVelocidad(char tecla, int& ms)
    {
        if (tecla == '-')
        {
            if (ms > 1000)     ms -= 1000;
            else if (ms > 100) ms -= 100;
            else               ms = 100;
        }
        else if (tecla == '+')
        {
            if (ms < 1000) ms += 100;
            else           ms += 1000;
        }
    }

    inline void rect(sf::RenderWindow& v, float x, float y, float w, float h, sf::Color relleno, sf::Color borde, float grosor = 2.f){

        sf::RectangleShape r(sf::Vector2f(w, h));
        r.setPosition(sf::Vector2f(x, y));
        r.setFillColor(relleno);
        r.setOutlineColor(borde);
        r.setOutlineThickness(grosor);
        v.draw(r);
    }

    inline void texto(sf::RenderWindow& v, const sf::Font& f, const std::string& s, unsigned int tam, sf::Color color, float x, float y, Alin alin, bool negrita = false){

        sf::Text t(f, s, tam);
        t.setFillColor(color);
        if (negrita) t.setStyle(sf::Text::Bold);

        sf::FloatRect b = t.getLocalBounds();
        float ox = b.position.x;
        if (alin == Alin::Cen) ox = b.position.x + b.size.x / 2.f;
        if (alin == Alin::Der) ox = b.position.x + b.size.x;

        t.setOrigin(sf::Vector2f(ox, b.position.y + b.size.y / 2.f));
        t.setPosition(sf::Vector2f(x, y));
        v.draw(t);
    }

    inline void barra(sf::RenderWindow& v, const sf::Font& f, float y, const std::string& titulo){
        rect(v, MARGEN, y, ANCHO_CONT, ALTO_BARRA, sf::Color(22, 58, 120), sf::Color(60, 110, 190));
        texto(v, f, titulo, 18, sf::Color(235, 242, 255), MARGEN + ANCHO_CONT / 2.f, y + ALTO_BARRA / 2.f, Alin::Cen, true);
    }

    inline void caja(sf::RenderWindow& v, float y, float alto){
        rect(v, MARGEN, y, ANCHO_CONT, alto, sf::Color(11, 27, 61), sf::Color(45, 90, 160));
    }

    inline void fila(sf::RenderWindow& v, const sf::Font& f, float yCaja, int i, const std::string& etiqueta, const std::string& valor){
        float yc = yCaja + RELLENO + i * ALTO_FILA + ALTO_FILA / 2.f;
        texto(v, f, etiqueta, 15, sf::Color(150, 182, 232), MARGEN + 12.f, yc, Alin::Izq);
        texto(v, f, valor, 15, sf::Color(228, 238, 255), MARGEN + ANCHO_CONT - 12.f, yc, Alin::Der);
    }

    inline void boton(sf::RenderWindow& v, const sf::Font& f, float x, const std::string& rotulo, bool encima, bool presionado)
    {
        sf::Color fondo(28, 66, 140);
        if (encima)     fondo = sf::Color(45, 95, 185);
        if (presionado) fondo = sf::Color(16, 42, 98);

        rect(v, x, BTN_Y, BTN_ANCHO, BTN_ALTO, fondo, sf::Color(90, 140, 220));
        texto(v, f, rotulo, 28, sf::Color(240, 246, 255), x + BTN_ANCHO / 2.f, BTN_Y + BTN_ALTO / 2.f, Alin::Cen, true);
    }

    inline void dibujar(sf::RenderWindow& v, const sf::Font& f, const DatosVentana& d)
    {
        v.clear(sf::Color(6, 14, 34));

        barra(v, f, Y_BARRA_CONFIG, "CONFIGURACION");
        caja(v, Y_CAJA_CONFIG, ALTO_CAJA_CONFIG);
        fila(v, f, Y_CAJA_CONFIG, 0, "Metodo de colocacion", d.metodo);
        fila(v, f, Y_CAJA_CONFIG, 1, "Memoria total", std::to_string(d.memKB) + " KB");
        fila(v, f, Y_CAJA_CONFIG, 2, "Cuanto del sistema", std::to_string(d.quantum));
        fila(v, f, Y_CAJA_CONFIG, 3, "Tamano max. de proceso", std::to_string(d.tamMax) + " KB");
        fila(v, f, Y_CAJA_CONFIG, 4, "Cuanto max. de proceso", std::to_string(d.cuantoMax));

        barra(v, f, Y_BARRA_CICLO, "CICLO: " + std::to_string(d.ciclos));
        caja(v, Y_CAJA_RESULT, ALTO_CAJA_RESULT);

        double ocupacionMedia = (d.ciclos > 0) ? d.sumaOcupacion / d.ciclos : 0.0;
        double porcEspera     = (d.ciclos > 0) ? 100.0 * d.ciclosEspera / d.ciclos : 0.0;
        double procPorCiclo   = (d.ciclos > 0) ? static_cast<double>(d.terminados) / d.ciclos : 0.0;
        std::string atencion  = (d.terminados > 0) ? num(static_cast<double>(d.sumaAtencion) / d.terminados, 2) + " ciclos" : "sin datos";

        fila(v, f, Y_CAJA_RESULT, 0, "Ciclos ejecutados", std::to_string(d.ciclos));
        fila(v, f, Y_CAJA_RESULT, 1, "Procesos admitidos", std::to_string(d.admitidos));
        fila(v, f, Y_CAJA_RESULT, 2, "Procesos atendidos (total)", std::to_string(d.terminados));
        fila(v, f, Y_CAJA_RESULT, 3, "Procesos aun en memoria", std::to_string(d.admitidos - d.terminados));
        fila(v, f, Y_CAJA_RESULT, 4, "Ocupacion media memoria", num(ocupacionMedia, 2) + " %");
        fila(v, f, Y_CAJA_RESULT, 5, "Ciclos sin espacio", std::to_string(d.ciclosEspera) + " (" + num(porcEspera, 2) + " %)");
        fila(v, f, Y_CAJA_RESULT, 6, "Procesos terminados/ciclo", num(procPorCiclo, 2));
        fila(v, f, Y_CAJA_RESULT, 7, "Tiempo medio de atencion", atencion);

        barra(v, f, Y_BARRA_PANEL, "PANEL");
        caja(v, Y_CAJA_VEL, ALTO_CAJA_VEL);
        texto(v, f, "VELOCIDAD", 18, sf::Color(235, 242, 255), CENTRO_X, Y_CAJA_VEL + 26.f, Alin::Cen, true);

        sf::Vector2i m = sf::Mouse::getPosition(v);
        bool izq = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);
        float mx = static_cast<float>(m.x), my = static_cast<float>(m.y);

        bool sobreMenos = dentro(mx, my, BTN_MENOS_X, BTN_Y, BTN_ANCHO, BTN_ALTO);
        bool sobreMas   = dentro(mx, my, BTN_MAS_X,   BTN_Y, BTN_ANCHO, BTN_ALTO);

        boton(v, f, BTN_MENOS_X, "-", sobreMenos, sobreMenos && izq);
        boton(v, f, BTN_MAS_X,   "+", sobreMas,   sobreMas && izq);

        v.display();
    }

    inline bool cargarFuente(sf::Font& f)
    {
        const char* candidatas[] = {
            "C:/Windows/Fonts/segoeui.ttf",
            "C:/Windows/Fonts/arial.ttf",
            "C:/Windows/Fonts/consola.ttf",
            "fuente.ttf",
            "arial.ttf"
        };
        for (const char* ruta : candidatas)
            if (f.openFromFile(ruta)) return true;
        return false;
    }
}


class VentanaSFML{
public:
    static VentanaSFML& instancia(){
        static VentanaSFML v;
        return v;
    }

    void actualizar(const DatosVentana& d, int& msPausa){
        if (!iniciada){
            iniciada = true;
            hilo = std::thread(&VentanaSFML::bucle, this);
        }

        std::string clics;
        {
            std::lock_guard<std::mutex> cerrojo(mtx);
            datos = d;
            clics.swap(pendientes);
        }
        for (char c : clics) vsfml::ajustarVelocidad(c, msPausa);
    }

    void finalizar(bool esperarAlUsuario){
        if (!iniciada) return;

        if (esperarAlUsuario){
            if (abierta)
                std::cout << "\nCierre la ventana grafica (X) para terminar el programa.\n" << std::flush;
        }
        else{
            detener = true;
        }

        if (hilo.joinable()) hilo.join();
    }

    ~VentanaSFML(){
        detener = true;
        if (hilo.joinable()) hilo.join();
    }

private:
    VentanaSFML() = default;
    VentanaSFML(const VentanaSFML&) = delete;
    VentanaSFML& operator=(const VentanaSFML&) = delete;

    void bucle(){
        sf::Font fuente;
        if (!vsfml::cargarFuente(fuente)){
            std::cerr << "[Ventana] No se encontro ninguna fuente .ttf; " "la ventana grafica no se mostrara.\n";
            return;
        }

        sf::RenderWindow ventana(sf::VideoMode({vsfml::ANCHO, vsfml::ALTO}), "Simulador - Panel", sf::Style::Titlebar | sf::Style::Close);
        ventana.setFramerateLimit(30);
        abierta = true;

        while (ventana.isOpen() && !detener){
            while (const std::optional evento = ventana.pollEvent()){
                if (evento->is<sf::Event::Closed>()){
                    ventana.close();
                }
                else if (const auto* clic = evento->getIf<sf::Event::MouseButtonPressed>()){
                    if (clic->button == sf::Mouse::Button::Left){
                        float mx = static_cast<float>(clic->position.x);
                        float my = static_cast<float>(clic->position.y);

                        if (vsfml::dentro(mx, my, vsfml::BTN_MENOS_X, vsfml::BTN_Y, vsfml::BTN_ANCHO, vsfml::BTN_ALTO))
                            agregarClic('-');
                        else if (vsfml::dentro(mx, my, vsfml::BTN_MAS_X, vsfml::BTN_Y, vsfml::BTN_ANCHO, vsfml::BTN_ALTO))
                            agregarClic('+');
                    }
                }
            }

            if (!ventana.isOpen()) break;

            DatosVentana copia;
            {
                std::lock_guard<std::mutex> cerrojo(mtx);
                copia = datos;
            }
            vsfml::dibujar(ventana, fuente, copia);
        }

        if (ventana.isOpen()) ventana.close();
        abierta = false;
    }

    void agregarClic(char c){
        std::lock_guard<std::mutex> cerrojo(mtx);
        pendientes += c;
    }

    std::thread hilo;
    std::mutex mtx;
    std::atomic<bool> detener{false};
    std::atomic<bool> abierta{false};
    bool iniciada = false;
    DatosVentana datos;
    std::string pendientes;   
};


inline void actualizarVentana(const std::string& metodo, int memKB, int quantum, int tamMax, int cuantoMax, int ciclos, int admitidos, int terminados, int ciclosEspera, double sumaOcupacion, long long sumaAtencion, int& msPausa){
    DatosVentana d;
    d.metodo = metodo;
    d.memKB = memKB;
    d.quantum = quantum;
    d.tamMax = tamMax;
    d.cuantoMax = cuantoMax;
    d.ciclos = ciclos;
    d.admitidos = admitidos;
    d.terminados = terminados;
    d.ciclosEspera = ciclosEspera;
    d.sumaOcupacion = sumaOcupacion;
    d.sumaAtencion = sumaAtencion;

    VentanaSFML::instancia().actualizar(d, msPausa);
}

inline void cerrarVentana(bool esperarAlUsuario = true){
    
    VentanaSFML::instancia().finalizar(esperarAlUsuario);
}