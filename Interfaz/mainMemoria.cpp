#include <SFML/Graphics.hpp>

#include <iostream>
#include <optional>
#include <string>

#include "modulos.hpp"

#include <SFML/Graphics.hpp>

#include <list>
#include <string>
#include <cmath>
#include <cstdint>

inline sf::Color hsvAColor(float h, float s, float v)
{
    const float c = v * s;
    const float hp = std::fmod(h, 360.f) / 60.f;
    const float x = c * (1.f - std::fabs(std::fmod(hp, 2.f) - 1.f));

    float r = 0.f, g = 0.f, b = 0.f;
    if(hp < 1.f) { 
        r = c; g = x; 
    }else if(hp < 2.f) {
        r = x; g = c; 
    }else if (hp < 3.f) {
        g = c; b = x; 
    }else if (hp < 4.f) {
        g = x; b = c;
    }else if (hp < 5.f) { 
        r = x; b = c; 
    }else{ 
        r = c; b = x; 
    }

    const float m = v - c;
    return sf::Color(static_cast<std::uint8_t>((r + m) * 255.f), static_cast<std::uint8_t>((g + m) * 255.f), static_cast<std::uint8_t>((b + m) * 255.f));
}

inline sf::Color colorProceso(int id)
{
    const float tono = 185.f + std::fmod(id * 37.f, 80.f);
    const float brillo = 0.60f + 0.12f * static_cast<float>(id % 3);
    return hsvAColor(tono, 0.55f, brillo);
}
class PanelMemoria
{
public:
    explicit PanelMemoria(const sf::Font& fuente) : fuente(fuente) {}

    void dibujar(sf::RenderTarget& destino, const std::list<Bloque>& bloques,
                 float x, float y, float ancho, float alto) const
    {
        int total = 0;
        int ocupado = 0;
        for (const Bloque& b : bloques)
        {
            total += b.tamanio;
            if (b.ID != 0) ocupado += b.tamanio;
        }
        if (total <= 0) return;

        const float margenSup = 44.f;
        const float margenInf = 44.f;
        const float barraAncho = ancho * 0.5f;
        const float barraX = x + (ancho - barraAncho) / 2.f;
        const float barraY = y + margenSup;
        const float barraAlto = alto - margenSup - margenInf;

        escribir(destino, "MEMORIA", 20, colorTitulo, x + ancho / 2.f, y + 22.f);

        sf::RectangleShape fondo({barraAncho, barraAlto});
        fondo.setPosition({barraX, barraY});
        fondo.setFillColor(colorFondoBarra);
        destino.draw(fondo);

        int direccion = 0;
        float ultimaEtiquetaY = -1000.f;

        for (const Bloque& b : bloques)
        {
            const float bloqueY = barraY + barraAlto * direccion / total;
            const float bloqueAlto = barraAlto * b.tamanio / total;
            const bool hueco = (b.ID == 0);
            const sf::Color relleno = hueco ? colorHueco : colorProceso(b.ID);

            sf::RectangleShape rect({barraAncho, bloqueAlto});
            rect.setPosition({barraX, bloqueY});
            rect.setFillColor(relleno);
            rect.setOutlineThickness(-1.f);
            rect.setOutlineColor(colorBorde);
            destino.draw(rect);

            const float cx = barraX + barraAncho / 2.f;
            const float cy = bloqueY + bloqueAlto / 2.f;
            if (hueco)
            {
                if (bloqueAlto >= altoUnaLinea){
                        escribir(destino, std::to_string(b.tamanio) + " KB", 14, colorTextoHueco, cx, cy);
                }
            }
            else
            {
                const sf::Color tinta = tintaSobre(relleno);
                const std::string idYTam = "P" + std::to_string(b.ID) + "   " + std::to_string(b.tamanio) + " KB";
                if (bloqueAlto >= altoDosLineas)
                {
                    escribir(destino, idYTam, 14, tinta, cx, cy - 9.f);
                    escribir(destino, "cuanto " + std::to_string(b.cuanto), 14, tinta, cx, cy + 9.f);
                }
                else if (bloqueAlto >= altoUnaLinea)
                {
                    escribir(destino, idYTam + "  q" + std::to_string(b.cuanto), 14, tinta, cx, cy);
                }
            }

            if (bloqueY - ultimaEtiquetaY >= 16.f)
            {
                escribirDerecha(destino, std::to_string(direccion), 12, colorEtiqueta, barraX - 8.f, bloqueY);
                ultimaEtiquetaY = bloqueY;
            }
            direccion += b.tamanio;
        }

        const float finBarra = barraY + barraAlto;
        if (finBarra - ultimaEtiquetaY >= 16.f)
            escribirDerecha(destino, std::to_string(total), 12, colorEtiqueta, barraX - 8.f, finBarra);

        const int porcentaje = ocupado * 100 / total;
        escribir(destino,
                 "Ocupada: " + std::to_string(ocupado) + " / " + std::to_string(total) +
                     " KB (" + std::to_string(porcentaje) + "%)",
                 14, colorTitulo, x + ancho / 2.f, y + alto - 20.f);
    }

private:
    const sf::Font& fuente;

    const float altoUnaLinea = 20.f;
    const float altoDosLineas = 40.f;

    const sf::Color colorFondoBarra = sf::Color(6, 12, 30);
    const sf::Color colorHueco = sf::Color(30, 46, 80);
    const sf::Color colorBorde = sf::Color(10, 20, 45);
    const sf::Color colorTextoHueco = sf::Color(130, 150, 185);
    const sf::Color colorTitulo = sf::Color(200, 215, 240);
    const sf::Color colorEtiqueta = sf::Color(110, 130, 165);

    static sf::Color tintaSobre(const sf::Color& fondo)
    {
        const float luminancia = 0.299f * fondo.r + 0.587f * fondo.g + 0.114f * fondo.b;
        return luminancia > 140.f ? sf::Color(10, 20, 45) : sf::Color(255, 255, 255);
    }

    void escribir(sf::RenderTarget& destino, const std::string& s, unsigned tam,
                  const sf::Color& color, float cx, float cy) const
    {
        sf::Text t(fuente, s, tam);
        t.setFillColor(color);
        const sf::FloatRect lb = t.getLocalBounds();
        t.setOrigin({lb.position.x + lb.size.x / 2.f, lb.position.y + lb.size.y / 2.f});
        t.setPosition({cx, cy});
        destino.draw(t);
    }

    void escribirDerecha(sf::RenderTarget& destino, const std::string& s, unsigned tam,
                         const sf::Color& color, float px, float cy) const
    {
        sf::Text t(fuente, s, tam);
        t.setFillColor(color);
        const sf::FloatRect lb = t.getLocalBounds();
        t.setOrigin({lb.position.x + lb.size.x, lb.position.y + lb.size.y / 2.f});
        t.setPosition({px, cy});
        destino.draw(t);
    }
};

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
    return 0;
}

