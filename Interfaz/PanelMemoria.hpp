#pragma once

#include <SFML/Graphics.hpp>

#include <list>
#include <string>

#include "ColorProceso.hpp"
#include "modulos.hpp"  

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