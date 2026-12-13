#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <deque>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <list>
#include <map>
#include <optional>
#include <random>
#include <sstream>
#include <string>
#include <vector>
#include "modulos.hpp"

namespace ui
{
    namespace color
    {
        inline const sf::Color fondoArriba {0x15, 0x32, 0x5B};
        inline const sf::Color fondoAbajo  {0x0E, 0x21, 0x3E};
        inline const sf::Color fondoPanel  {0x16, 0x2E, 0x52};
        inline const sf::Color fondoBarra  {0x10, 0x23, 0x40};
        inline const sf::Color bordePanel  {0x3B, 0x66, 0xA3};
        inline const sf::Color encabezado  {0x21, 0x45, 0x7A};
        inline const sf::Color tituloTexto {0xE6, 0xF0, 0xFF};
        inline const sf::Color cicloTexto  {0xA8, 0xC7, 0xF0};
        inline const sf::Color separador   {0x28, 0x4D, 0x82};
        inline const sf::Color etiqueta    {0x9B, 0xB8, 0xE0};
        inline const sf::Color etiquetaFila{0xC8, 0xDC, 0xF8};
        inline const sf::Color flecha      {0x7A, 0xA2, 0xD8};

        inline const sf::Color procFondo   {0x2B, 0x63, 0xB8};
        inline const sf::Color procFondoAtt{0x1D, 0x4E, 0x9E};
        inline const sf::Color procClaro   {0x7C, 0xB5, 0xEC};
        inline const sf::Color procBorde   {0x75, 0xB2, 0xF8};
        inline const sf::Color procTexto   {0xF2, 0xF7, 0xFF};

        inline const sf::Color huecoRelleno {0x1B, 0x38, 0x63};
        inline const sf::Color huecoBorde   {0x64, 0x8B, 0xC2};
        inline const sf::Color huecoTexto   {0xB6, 0xCE, 0xEE};

        inline const sf::Color nuevoFondo   {0x1E, 0x42, 0x75};
        inline const sf::Color nuevoBorde   {0x7D, 0xD3, 0xFC};
        inline const sf::Color nuevoTexto   {0xE0, 0xF2, 0xFE};

        inline const sf::Color btnNormal    {0x1E, 0x48, 0x8A};
        inline const sf::Color btnHover     {0x2D, 0x63, 0xB8};
        inline const sf::Color btnPresionado{0x13, 0x31, 0x63};

        inline const sf::Color puntoEntra   {0x38, 0xBD, 0xF8};
        inline const sf::Color puntoSale    {0xFB, 0xBF, 0x24};
        inline const sf::Color puntoCondensa{0xA7, 0x8B, 0xFA};

        inline const sf::Color rojoSalida   {0xC4, 0x56, 0x56};
        inline const sf::Color rojoTexto    {0xFF, 0x8A, 0x8A};
        inline const sf::Color gatoCuerpo   {0xF5, 0xF3, 0xEB};
        inline const sf::Color gatoTrazo    {0x12, 0x29, 0x4A};
        inline const sf::Color gatoRosa     {0xE8, 0x8C, 0x9B};
    } 

inline sf::Color mezclar(sf::Color a, sf::Color b, float t)
{
    auto mez = [&](int x, int y)
    {
        return static_cast<uint8_t>(x + (y - x) * clamp(t, 0.f, 1.f));
    };
    return sf::Color(mez(a.r, b.r), mez(a.g, b.g), mez(a.b, b.b));
}

inline sf::Color hsvAColor(float h, float s, float v)
{
    const float c = v * s;
    const float hp = fmod(h, 360.f) / 60.f;
    const float x = c * (1.f - fabs(fmod(hp, 2.f) - 1.f));

    float r = 0.f, g = 0.f, b = 0.f;
    if (hp < 1.f)
    { 
        r = c; g = x; 
    }
    else if (hp < 2.f)
    { 
        r = x; g = c; 
    }
    else if (hp < 3.f)
    { 
        g = c; b = x; 
    }
    else if (hp < 4.f)
    {
        g = x; b = c; 
    }
    else if (hp < 5.f)
    { 
        r = x; b = c;
    }
    else
    {
        r = c; b = x;
    }

    const float m = v - c;
    return sf::Color
    (
        static_cast<uint8_t>((r + m) * 255.f),
        static_cast<uint8_t>((g + m) * 255.f),
        static_cast<uint8_t>((b + m) * 255.f)
    );
}

inline sf::Color colorProceso(int id)
{
    const float tono = 195.f + fmod(id * 37.f, 65.f);
    const float brillo = 0.68f + 0.10f * static_cast<float>(id % 3);
    return hsvAColor(tono, 0.58f, brillo);
}

inline string formatearDecimal(double v, int decimales)
{
    ostringstream ss;
    ss << fixed << setprecision(decimales) << v;
    return ss.str();
}

class PanelMemoria
{
    public:
        explicit PanelMemoria(const sf::Font& fuente) : fuente_(fuente) {}

        void dibujar(sf::RenderTarget& destino, const list<Bloque>& bloques, float x, float y, float ancho, float alto) const {
            int total = 0;
            for (const Bloque& b : bloques)
            {
                total += b.tamanio;
            }
            if (total <= 0)
            {
                return;
            }

            sf::RectangleShape tarjeta({ancho, alto});
            tarjeta.setPosition({x, y});
            tarjeta.setFillColor(color::fondoPanel);
            tarjeta.setOutlineColor(color::bordePanel);
            tarjeta.setOutlineThickness(-1.f);
            destino.draw(tarjeta);

            constexpr float ENC_H = 36.f;
            sf::RectangleShape enc({ancho, ENC_H});
            enc.setPosition({x, y});
            enc.setFillColor(color::encabezado);
            destino.draw(enc);

            sf::RectangleShape sep({ancho, 1.f});
            sep.setPosition({x, y + ENC_H});
            sep.setFillColor(color::separador);
            destino.draw(sep);

            escribirIzquierda(destino, "Memoria Principal", 15, color::tituloTexto, x + 14.f, y + ENC_H / 2.f);

            const float margenSup = ENC_H + 18.f;
            const float margenInf = 38.f;
            const float barraAncho = ancho * 0.52f;
            const float barraX = x + (ancho - barraAncho) / 2.f + 14.f;
            const float barraY = y + margenSup;
            const float barraAlto = alto - margenSup - margenInf;

            sf::RectangleShape fondo({barraAncho, barraAlto});
            fondo.setPosition({barraX, barraY});
            fondo.setFillColor(color::fondoBarra);
            fondo.setOutlineColor(color::bordePanel);
            fondo.setOutlineThickness(1.f);
            destino.draw(fondo);

            int direccion = 0;
            float ultimaEtiquetaY = -1000.f;

            for (const Bloque& b : bloques)
            {
                const float bloqueY = barraY + barraAlto * direccion / total;
                const float bloqueAlto = barraAlto * b.tamanio / total;
                const bool hueco = (b.ID == 0);
                const sf::Color relleno = hueco ? color::huecoRelleno : colorProceso(b.ID);

                sf::RectangleShape rect({barraAncho, bloqueAlto});
                rect.setPosition({barraX, bloqueY});
                rect.setFillColor(relleno);
                rect.setOutlineThickness(-1.f);
                rect.setOutlineColor(hueco ? color::huecoBorde : color::fondoAbajo);
                destino.draw(rect);

                const float cx = barraX + barraAncho / 2.f;
                const float cy = bloqueY + bloqueAlto / 2.f;
                if (hueco)
                {
                    if (bloqueAlto >= altoUnaLinea)
                    {
                        escribirCentro(destino, to_string(b.tamanio) + " KB", 13, color::huecoTexto, cx, cy);
                    }
                }
                else
                {
                    const sf::Color tinta = tintaSobre(relleno);
                    const string idYTam = "P" + to_string(b.ID) + "  " + to_string(b.tamanio) + " KB";
                    if (bloqueAlto >= altoDosLineas)
                    {
                        escribirCentro(destino, idYTam, 13, tinta, cx, cy - 8.f);
                        escribirCentro(destino, "cuanto: " + to_string(b.cuanto), 12, tinta, cx, cy + 8.f);
                    }
                    else if (bloqueAlto >= altoUnaLinea)
                    {
                        escribirCentro(destino, idYTam + " (q" + to_string(b.cuanto) + ")", 12, tinta, cx, cy);
                    }
                }

                if (bloqueY - ultimaEtiquetaY >= 15.f)
                {
                    escribirDerecha(destino, to_string(direccion), 12, color::etiqueta, barraX - 10.f, bloqueY);
                    ultimaEtiquetaY = bloqueY;
                }
                direccion += b.tamanio;
            }

            const float finBarra = barraY + barraAlto;
            if (finBarra - ultimaEtiquetaY >= 15.f)
            {
                escribirDerecha(destino, to_string(total), 12, color::etiqueta, barraX - 10.f, finBarra);
            }
            
        }

    private:
        const sf::Font& fuente_;
        const float altoUnaLinea = 18.f;
        const float altoDosLineas = 36.f;

        static sf::Color tintaSobre(const sf::Color& fondo)
        {
            const float luminancia = 0.299f * fondo.r + 0.587f * fondo.g + 0.114f * fondo.b;
            return luminancia > 145.f ? sf::Color(12, 26, 48) : sf::Color(245, 250, 255);
        }

        void escribirCentro(sf::RenderTarget& destino, const string& s, unsigned tam, const sf::Color& color, float cx, float cy) const
        {
            sf::Text t(fuente_, sf::String::fromUtf8(s.begin(), s.end()), tam);
            t.setFillColor(color);
            const sf::FloatRect lb = t.getLocalBounds();
            t.setOrigin({lb.position.x + lb.size.x / 2.f, lb.position.y + lb.size.y / 2.f});
            t.setPosition({round(cx), round(cy)});
            destino.draw(t);
        }

        void escribirIzquierda(sf::RenderTarget& destino, const string& s, unsigned tam, const sf::Color& color, float px, float cy) const
        {
            sf::Text t(fuente_, sf::String::fromUtf8(s.begin(), s.end()), tam);
            t.setFillColor(color);
            const sf::FloatRect lb = t.getLocalBounds();
            t.setOrigin({lb.position.x, lb.position.y + lb.size.y / 2.f});
            t.setPosition({round(px), round(cy)});
            destino.draw(t);
        }

        void escribirDerecha(sf::RenderTarget& destino, const string& s, unsigned tam, const sf::Color& color, float px, float cy) const
        {
            sf::Text t(fuente_, sf::String::fromUtf8(s.begin(), s.end()), tam);
            t.setFillColor(color);
            const sf::FloatRect lb = t.getLocalBounds();
            t.setOrigin({lb.position.x + lb.size.x, lb.position.y + lb.size.y / 2.f});
            t.setPosition({round(px), round(cy)});
            destino.draw(t);
        }
};

struct Tarjeta
{
    int id = 0;
    int tamanio = 0;
    int cuanto = 0;
};

enum class Ajuste
{
    Mejor,
    Peor
};

struct DatosPanel
{
    int ciclo = 0;
    Ajuste ajuste = Ajuste::Mejor;

    optional<Tarjeta> enEspera;
    optional<Tarjeta> entra;
    optional<Tarjeta> huecoDestino;
    optional<Tarjeta> descargado;
    vector<Tarjeta> huecosUnidos;
    optional<Tarjeta> huecoResultante;
};

class PanelProcesos
{
    public:
        static constexpr float ANCHO = 500.f;
        static constexpr float ALTO  = 248.f;

        explicit PanelProcesos(const sf::Font& fuente) : fuente_(fuente) {}

        void setPosicion(sf::Vector2f p)
        {
            pos_ = p;
        }

        void actualizar(const DatosPanel& d)
        {
            const int idEspera = d.enEspera ? d.enEspera->id : -1;
            if (idEspera < 0 || idEspera != ultimoIdEspera_)
            {
                ciclosEspera_ = 0;
            }
            else if (d.ciclo == ultimoCiclo_ + 1)
            {
                ciclosEspera_++;
            }
            else if (d.ciclo != ultimoCiclo_)
            {
                ciclosEspera_ = 0;
            }
            ultimoIdEspera_ = idEspera;
            ultimoCiclo_ = d.ciclo;
            datos_ = d;
        }

        void dibujar(sf::RenderTarget& destino) const
        {
            sf::RenderStates estados;
            estados.transform.translate(pos_);
            const Lienzo l{destino, estados, fuente_};

            constexpr float ENC_H = 36.f;
            constexpr float SEC1 = ENC_H;
            constexpr float SEC2 = ENC_H + 64.f;
            constexpr float X0 = 14.f;
            constexpr float XC = 128.f;

            l.rect(0, 0, ANCHO, ALTO, color::fondoPanel);
            l.rect(0, 0, ANCHO, ENC_H, color::encabezado);
            l.texto("Procesos", X0, ENC_H / 2.f, 15, color::tituloTexto);

            l.rect(0, SEC1, ANCHO, 1, color::separador);
            l.rect(0, SEC2, ANCHO, 1, color::separador);

            l.texto("Esperando entrar", X0, SEC1 + 16.f, 12, color::etiqueta);
            {
                const float yc = SEC1 + 44.f;
                float x = X0;
                if (datos_.enEspera) 
                {
                    x += l.tarjeta(*datos_.enEspera, Estilo::Proceso, x, yc) + 10.f;
                    const string nota = "espera " + to_string(ciclosEspera_) + (ciclosEspera_ == 1 ? " ciclo" : " ciclos");
                    l.texto(nota, x, yc, 12, color::etiqueta);
                }
                else 
                {
                    l.texto("Ninguno", x, yc, 12, color::etiqueta);
                }
            }

            l.texto("Eventos del ciclo", X0, SEC2 + 16.f, 12, color::etiqueta);
            const float fila1 = SEC2 + 44.f;
            const float fila2 = fila1 + 38.f;
            const float fila3 = fila2 + 38.f;
            l.etiquetaFila("Entrando", color::puntoEntra, X0, fila1);
            l.etiquetaFila("Descargando", color::puntoSale, X0, fila2);
            l.etiquetaFila("Condensando", color::puntoCondensa, X0, fila3);

            dibujarEntrando(l, XC, fila1);
            dibujarDescargando(l, XC, fila2);
            dibujarCondensando(l, XC, fila3);

            l.rect(0, 0, ANCHO, ALTO, sf::Color::Transparent, color::bordePanel, -1.f);
        }

    private:
        enum class Estilo
        {
            Proceso,
            Hueco,
            HuecoNuevo
        };
        struct Lienzo
        {
            sf::RenderTarget& destino;
            sf::RenderStates estados;
            const sf::Font& fuente;

            static sf::String utf8(const string& s)
            {
                return sf::String::fromUtf8(s.begin(), s.end());
            }

            void rect(float x, float y, float w, float h, sf::Color relleno, sf::Color borde = sf::Color::Transparent, float grosor = 0.f) const
            {
                sf::RectangleShape r({w, h});
                r.setPosition({x, y});
                r.setFillColor(relleno);
                if (grosor != 0.f)
                {
                    r.setOutlineColor(borde);
                    r.setOutlineThickness(grosor);
                }
                destino.draw(r, estados);
            }

            float ancho(const string& s, unsigned tam) const
            {
                const sf::Text t(fuente, utf8(s), tam);
                const size_t n = t.getString().getSize();
                return t.findCharacterPos(n).x - t.findCharacterPos(0).x;
            }

            void texto(const string& s, float x, float yc, unsigned tam, sf::Color c) const
            {
                sf::Text t(fuente, utf8(s), tam);
                t.setFillColor(c);
                t.setPosition({round(x), round(yc - fuente.getLineSpacing(tam) / 2.f)});
                destino.draw(t, estados);
            }

            static string aTexto(const Tarjeta& t)
            {
                return "[" + to_string(t.id) + "," + to_string(t.tamanio) + "," + to_string(t.cuanto) + "]";
            }

            float anchoTarjeta(const Tarjeta& t) const
            { 
                return ancho(aTexto(t), 13) + 16.f;
            }

            void bordePunteado(float x, float y, float w, float h, sf::Color c) const
            {
                constexpr float DASH = 4.f, PASO = 7.f;
                for (float px = x; px < x + w; px += PASO)
                {
                    const float len = min(DASH, x + w - px);
                    rect(px, y, len, 1.f, c);
                    rect(px, y + h - 1.f, len, 1.f, c);
                }
                for (float py = y; py < y + h; py += PASO)
                {
                    const float len = min(DASH, y + h - py);
                    rect(x, py, 1.f, len, c);
                    rect(x + w - 1.f, py, 1.f, len, c);
                }
            }

            float tarjeta(const Tarjeta& t, Estilo estilo, float x, float yc) const
            {
                constexpr float H = 24.f;
                const float w = anchoTarjeta(t);
                const float y = round(yc - H / 2.f);
                sf::Color txt;
                switch (estilo)
                {
                    case Estilo::Proceso:
                        rect(x, y, w, H, color::procFondo, color::procBorde, -1.f);
                        txt = color::procTexto;
                        break;
                    case Estilo::HuecoNuevo:
                        rect(x, y, w, H, color::nuevoFondo, color::nuevoBorde, -1.f);
                        txt = color::nuevoTexto;
                        break;
                    default:
                        bordePunteado(x, y, w, H, color::huecoBorde);
                        txt = color::huecoTexto;
                        break;
                }
                texto(aTexto(t), x + 8.f, yc, 13, txt);
                return w;
            }

            float flecha(float x, float yc) const
            {
                rect(x, round(yc) - 1.f, 13.f, 2.f, color::flecha);
                sf::ConvexShape punta(3);
                punta.setPoint(0, {x + 20.f, yc});
                punta.setPoint(1, {x + 12.f, yc - 5.f});
                punta.setPoint(2, {x + 12.f, yc + 5.f});
                punta.setFillColor(color::flecha);
                destino.draw(punta, estados);
                return 20.f;
            }

            float mas(float x, float yc) const
            {
                texto("+", x, yc, 15, color::flecha);
                return ancho("+", 15);
            }

            void etiquetaFila(const string& s, sf::Color punto, float x, float yc) const
            {
                sf::CircleShape c(4.f);
                c.setFillColor(punto);
                c.setPosition({x, yc - 4.f});
                destino.draw(c, estados);
                texto(s, x + 16.f, yc, 13, color::etiquetaFila);
            }
        };

        static constexpr float GAP = 8.f;

        void dibujarEntrando(const Lienzo& l, float x, float yc) const
        {
            if (!datos_.entra)
            {
                l.texto("Ninguno", x, yc, 12, color::etiqueta);
                return;
            }
            x += l.tarjeta(*datos_.entra, Estilo::Proceso, x, yc) + GAP;
            if (datos_.huecoDestino)
            {
                x += l.flecha(x, yc) + GAP;
                x += l.tarjeta(*datos_.huecoDestino, Estilo::Hueco, x, yc) + 10.f;
                l.texto(datos_.ajuste == Ajuste::Mejor ? "(hueco mas chico)" : "(hueco mas grande)", x, yc, 12, color::etiqueta);
            }
        }

        void dibujarDescargando(const Lienzo& l, float x, float yc) const
        {
            if (!datos_.descargado)
            {
                l.texto("Ninguno", x, yc, 12, color::etiqueta);
                return;
            }
            x += l.tarjeta(*datos_.descargado, Estilo::Proceso, x, yc) + GAP;
            x += l.flecha(x, yc) + GAP;
            l.tarjeta(Tarjeta{0, datos_.descargado->tamanio, 0}, Estilo::Hueco, x, yc);
        }

        void dibujarCondensando(const Lienzo& l, float x, float yc) const
        {
            const auto& hs = datos_.huecosUnidos;
            if (hs.size() < 2)
            {
                l.texto("Ninguno", x, yc, 12, color::etiqueta);
                return;
            }

            const Tarjeta resultado = *datos_.huecoResultante;

            const float disponible = ANCHO - x - 14.f;
            float necesario = 20.f + GAP + l.anchoTarjeta(resultado);
            for (const Tarjeta& h : hs)
            {
                necesario += l.anchoTarjeta(h) + GAP;
            }
            necesario += static_cast<float>(hs.size() - 1) * (l.ancho("+", 15) + GAP);

            if (necesario <= disponible)
            {
                for (size_t i = 0; i < hs.size(); i++)
                {
                    if (i > 0)
                    {
                        x += l.mas(x, yc) + GAP;
                    }
                    x += l.tarjeta(hs[i], Estilo::Hueco, x, yc) + GAP;
                }
            }
            else
            {
                x += l.tarjeta(hs.front(), Estilo::Hueco, x, yc) + GAP;
                const string resto = "+ " + to_string(hs.size() - 1) + " mas";
                l.texto(resto, x, yc, 12, color::etiqueta);
                x += l.ancho(resto, 12) + GAP;
            }
            x += l.flecha(x, yc) + GAP;
            l.tarjeta(resultado, Estilo::HuecoNuevo, x, yc);
        }

        const sf::Font& fuente_;
        sf::Vector2f pos_{0.f, 0.f};

        DatosPanel datos_;
        int ciclosEspera_ = 0;
        int ultimoIdEspera_ = -1;
        int ultimoCiclo_ = -1;
};

struct DatosEstadisticas
{
    string metodo = "Mejor ajuste";
    int memKB = 4096;
    int quantum = 2;
    int tamMax = 1024;
    int cuantoMax = 10;

    int ciclos = 0;
    int admitidos = 0;
    int terminados = 0;
    int ciclosEspera = 0;
    double sumaOcupacion = 0.0;
    long long sumaAtencion = 0;
    map<int, int> cicloEntrada;
};

class PanelEstadisticas
{
    private:
        float x_, y_, ancho_, alto_;
        sf::FloatRect rectBtnMenos_;
        sf::FloatRect rectBtnMas_;

        static bool dentro(sf::Vector2f p, const sf::FloatRect& r)
        {
            return p.x >= r.position.x && p.x <= r.position.x + r.size.x && p.y >= r.position.y && p.y <= r.position.y + r.size.y;
        }

        void dibujarRect(sf::RenderTarget& v, float x, float y, float w, float h, sf::Color relleno, sf::Color borde, float grosor = 1.f) const
        {
            sf::RectangleShape r({w, h});
            r.setPosition({x, y});
            r.setFillColor(relleno);
            r.setOutlineColor(borde);
            r.setOutlineThickness(grosor);
            v.draw(r);
        }

        void dibujarTexto(sf::RenderTarget& v, const sf::Font& f, const string& s, unsigned tam, sf::Color col, float x, float yc, int alin, bool negrita = false) const
        {
            sf::Text t(f, sf::String::fromUtf8(s.begin(), s.end()), tam);
            t.setFillColor(col);
            if (negrita)
            {
                t.setStyle(sf::Text::Bold);
            }
            sf::FloatRect b = t.getLocalBounds();
            float ox = b.position.x;
            if (alin == 1)
            {
                ox = b.position.x + b.size.x / 2.f;
            }
            if (alin == 2)
            {
                ox = b.position.x + b.size.x;
            }

            t.setOrigin({ox, b.position.y + b.size.y / 2.f});
            t.setPosition({round(x), round(yc)});
            v.draw(t);
        }

        void dibujarEncabezado(sf::RenderTarget& v, const sf::Font& f, float y, const string& titulo) const
        {
            dibujarRect(v, x_, y, ancho_, 34.f, color::encabezado, color::bordePanel, -1.f);
            dibujarTexto(v, f, titulo, 15, color::tituloTexto, x_ + ancho_ / 2.f, y + 17.f, 1, true);
        }

        void dibujarFila(sf::RenderTarget& v, const sf::Font& f, float yCaja, int i, const string& etiq, const string& val) const
        {
            float yc = yCaja + 10.f + i * 26.f + 13.f;
            dibujarTexto(v, f, etiq, 14, color::etiqueta, x_ + 14.f, yc, 0);
            dibujarTexto(v, f, val,  14, color::tituloTexto, x_ + ancho_ - 14.f, yc, 2);
        }

    public:
        PanelEstadisticas(float x, float y, float ancho, float alto) : x_(x), y_(y), ancho_(ancho), alto_(alto)
        {
            constexpr float btnW = 64.f;
            constexpr float btnH = 44.f;
            constexpr float sep  = 110.f;
            float centroX = x_ + ancho_ / 2.f;
            float btnY = y_ + alto_ - 68.f;

            rectBtnMenos_ = {{centroX - sep / 2.f - btnW, btnY}, {btnW, btnH}};
            rectBtnMas_   = {{centroX + sep / 2.f, btnY},        {btnW, btnH}};
        }

        static void ajustarVelocidad(char accion, int& msPausa)
        {
            if (accion == '-')
            {
                if (msPausa > 1000)
                {
                    msPausa -= 1000;
                }
                else if (msPausa > 100)
                {
                    msPausa -= 100;
                }
            }
            else if (accion == '+')
            {
                if (msPausa < 1000)
                {
                    msPausa += 100;
                }
                else
                {
                    msPausa += 1000;
                }
            }
        }

        bool manejarClic(sf::Vector2f posRaton, int& msPausa) const
        {
            if (dentro(posRaton, rectBtnMenos_))
            {
                ajustarVelocidad('-', msPausa);
                return true;
            }
            if (dentro(posRaton, rectBtnMas_))
            {
                ajustarVelocidad('+', msPausa);
                return true;
            }
            return false;
        }

        void dibujar(sf::RenderTarget& v, const sf::Font& f, const DatosEstadisticas& d, int msPausa, sf::Vector2f posRaton, bool botonIzqPresionado) const 
        {
            const float gap = 14.f;

            float yConfigEnc = y_;
            float yConfigBox = yConfigEnc + 34.f;
            float hConfigBox = 5 * 26.f + 18.f; 
            dibujarEncabezado(v, f, yConfigEnc, "CONFIGURACION");
            dibujarRect(v, x_, yConfigBox, ancho_, hConfigBox, color::fondoPanel, color::bordePanel, -1.f);

            dibujarFila(v, f, yConfigBox, 0, "Metodo de colocacion",   d.metodo);
            dibujarFila(v, f, yConfigBox, 1, "Memoria total",          to_string(d.memKB) + " KB");
            dibujarFila(v, f, yConfigBox, 2, "Cuanto del sistema",     to_string(d.quantum));
            dibujarFila(v, f, yConfigBox, 3, "Tamaño max. proceso",    to_string(d.tamMax) + " KB");
            dibujarFila(v, f, yConfigBox, 4, "Cuanto max. proceso",    to_string(d.cuantoMax));

            float yResEnc = yConfigBox + hConfigBox + gap;
            float yResBox = yResEnc + 34.f;
            float hResBox = 8 * 26.f + 20.f;
            dibujarEncabezado(v, f, yResEnc, "ESTADISTICAS  |  CICLO " + to_string(d.ciclos));
            dibujarRect(v, x_, yResBox, ancho_, hResBox, color::fondoPanel, color::bordePanel, -1.f);

            double ocupacionMedia = (d.ciclos > 0) ? d.sumaOcupacion / d.ciclos : 0.0;
            double porcEspera = (d.ciclos > 0) ? 100.0 * d.ciclosEspera / d.ciclos : 0.0;
            double procPorCiclo = (d.ciclos > 0) ? static_cast<double>(d.terminados) / d.ciclos : 0.0;
            string atencion  = (d.terminados > 0) ? formatearDecimal(static_cast<double>(d.sumaAtencion) / d.terminados, 2) + " ciclos" : "sin datos";

            dibujarFila(v, f, yResBox, 0, "Ciclos ejecutados",          to_string(d.ciclos));
            dibujarFila(v, f, yResBox, 1, "Procesos admitidos",         to_string(d.admitidos));
            dibujarFila(v, f, yResBox, 2, "Procesos atendidos (total)", to_string(d.terminados));
            dibujarFila(v, f, yResBox, 3, "Procesos antes en memoria",    to_string(d.admitidos - d.terminados));
            dibujarFila(v, f, yResBox, 4, "Ocupacion media memoria",    formatearDecimal(ocupacionMedia, 2) + " %");
            dibujarFila(v, f, yResBox, 5, "Ciclos sin espacio",         to_string(d.ciclosEspera) + " (" + formatearDecimal(porcEspera, 2) + " %)");
            dibujarFila(v, f, yResBox, 6, "Procesos terminados/ciclo",  formatearDecimal(procPorCiclo, 2));
            dibujarFila(v, f, yResBox, 7, "Tiempo medio de atencion",   atencion);

            float yVelEnc = yResBox + hResBox + gap;
            float yVelBox = yVelEnc + 34.f;
            float hVelBox = (y_ + alto_) - yVelBox;
            dibujarEncabezado(v, f, yVelEnc, "VELOCIDAD DE SIMULACION");
            dibujarRect(v, x_, yVelBox, ancho_, hVelBox, color::fondoPanel, color::bordePanel, -1.f);

            string txtIntervalo = "Intervalo: " + to_string(msPausa) + " ms";
            dibujarTexto(v, f, txtIntervalo, 14, color::cicloTexto, x_ + ancho_ / 2.f, yVelBox + 28.f, 1);

            auto dibujarBoton = [&](const sf::FloatRect& r, const string& simbolo)
            {
                bool hover = dentro(posRaton, r);
                sf::Color bg = color::btnNormal;
                if (hover) bg = color::btnHover;
                if (hover && botonIzqPresionado) bg = color::btnPresionado;

                dibujarRect(v, r.position.x, r.position.y, r.size.x, r.size.y, bg, color::procBorde, -1.5f);
                dibujarTexto(v, f, simbolo, 26, color::tituloTexto, r.position.x + r.size.x / 2.f, r.position.y + r.size.y / 2.f - 2.f, 1, true);
            };

            dibujarBoton(rectBtnMenos_, "-");
            dibujarBoton(rectBtnMas_,   "+");

            dibujarTexto(v, f, "Mas Rapido", 12, color::etiqueta,  rectBtnMenos_.position.x + rectBtnMenos_.size.x / 2.f, rectBtnMenos_.position.y + rectBtnMenos_.size.y + 13.f, 1);
            dibujarTexto(v, f, "Mas lento", 12, color::etiqueta, rectBtnMas_.position.x + rectBtnMas_.size.x / 2.f, rectBtnMas_.position.y + rectBtnMas_.size.y + 13.f, 1);
        }
};


struct ConfigSim
{
    Metodo metodo = Metodo::MEJOR_AJUSTE;
    int memKB = 4096;
    int quantum = 2;
    int tamMax = 1024;
    int cuantoMax = 10; 
};

inline string nombreMetodo(Metodo m)
{
    return m == Metodo::MEJOR_AJUSTE ? "Mejor ajuste" : "Peor ajuste";
}

inline void rec(sf::RenderTarget& v, float x, float y, float w, float h, sf::Color relleno, sf::Color borde = sf::Color::Transparent, float grosor = 0.f)
{
    sf::RectangleShape r({w, h});
    r.setPosition({x, y});
    r.setFillColor(relleno);
    if (grosor != 0.f)
    {
        r.setOutlineColor(borde);
        r.setOutlineThickness(grosor);
    }
    v.draw(r);
}

inline float txt(sf::RenderTarget& v, const sf::Font& f, const string& s, unsigned tam, sf::Color col, float x, float yc, int alin = 0, bool negrita = false)
{
    sf::Text t(f, sf::String::fromUtf8(s.begin(), s.end()), tam);
    t.setFillColor(col);
    if (negrita)
    {
        t.setStyle(sf::Text::Bold);
    }
    const float ancho = t.findCharacterPos(t.getString().getSize()).x - t.findCharacterPos(0).x;
    float px = x;
    if (alin == 1)
    {
        px = x - ancho / 2.f;
    }
    if (alin == 2)
    {
        px = x - ancho;
    }
    t.setPosition({round(px), round(yc - f.getLineSpacing(tam) / 2.f)});
    v.draw(t);
    return ancho;
}

inline float fichaTecla(sf::RenderTarget& v, const sf::Font& f, const string& s, float x, float yc, float anchoMin = 0.f)
{
    constexpr float H = 22.f;
    sf::Text medir(f, sf::String::fromUtf8(s.begin(), s.end()), 12);
    const float ancho = medir.findCharacterPos(medir.getString().getSize()).x - medir.findCharacterPos(0).x;
    const float w = max(anchoMin, ancho + 16.f);
    rec(v, x, round(yc - H / 2.f), w, H, color::fondoBarra, color::bordePanel, -1.f);
    txt(v, f, s, 12, color::procTexto, x + w / 2.f, yc, 1);
    return w;
}

class PantallaInicio
{
    public:
        explicit PantallaInicio(const sf::Font& fuente) : fuente_(fuente) {}

        optional<Metodo> eleccion(sf::Keyboard::Key tecla) const
        {
            using K = sf::Keyboard::Key;
            if (tecla == K::Num1 || tecla == K::Numpad1)
            {
                return Metodo::MEJOR_AJUSTE;
            }
            if (tecla == K::Num2 || tecla == K::Numpad2)
            {
                return Metodo::PEOR_AJUSTE;
            }
            return nullopt;
        }

        void dibujar(sf::RenderTarget& v, float anchoVentana, float altoVentana) const
        {
            constexpr float CW = 580.f;
            constexpr float CH = 420.f;
            const float x = round((anchoVentana - CW) / 2.f);
            const float y = round((altoVentana - CH) / 2.f);

            rec(v, x, y, CW, CH, color::fondoPanel, color::bordePanel, -1.f);

            rec(v, x, y, CW, 84.f, color::encabezado);
            txt(v, fuente_, "Simulador de memoria y Round Robin", 22, color::tituloTexto, x + CW / 2.f, y + 32.f, 1, true);
            txt(v, fuente_, "Colocacion de procesos: mejor ajuste y peor ajuste", 14, color::cicloTexto, x + CW / 2.f, y + 62.f, 1);

            const float y0 = y + 84.f;
            rec(v, x, y0, CW, 1.f, color::separador);
            txt(v, fuente_, "Atajos de teclado durante la simulacion", 12, color::etiqueta, x + 28.f, y0 + 22.f);

            struct Atajo
            {
                const char* tecla; const char* texto;
            };

            const Atajo atajos[4] =
            {
                {"+ / -", "Velocidad"},
                {"M",     "Reiniciar y cambiar de metodo"},
                {"R",     "Reiniciar"},
                {"Esc",   "Terminar simulacion"}
            };

            for (int i = 0; i < 4; i++)
            {
                const float cx = x + 28.f + (i % 2) * (CW / 2.f - 4.f);
                const float cy = y0 + 54.f + (i / 2) * 30.f;
                const float w = fichaTecla(v, fuente_, atajos[i].tecla, cx, cy, 58.f);
                txt(v, fuente_, atajos[i].texto, 13, color::etiquetaFila, cx + w + 12.f, cy);
            }

            const float y1 = y0 + 110.f;
            rec(v, x, y1, CW, 1.f, color::separador);
            txt(v, fuente_, "Elige el metodo de colocacion", 12, color::etiqueta, x + 28.f, y1 + 22.f);

            opcion(v, x + 28.f, y1 + 40.f, CW - 56.f, "Mejor ajuste", "Usa el hueco mas chico donde cabe el proceso", "1");
            opcion(v, x + 28.f, y1 + 112.f, CW - 56.f, "Peor ajuste", "Usa el hueco mas grande disponible", "2");

            txt(v, fuente_, "Pulsa 1 o 2 para elegir     |     Esc: salir", 12, color::etiqueta,
                x + CW / 2.f, y1 + 192.f, 1);
        }

    private:
        const sf::Font& fuente_;

        void opcion(sf::RenderTarget& v, float x, float y, float w, const string& nombre, const string& descripcion, const string& tecla) const
        {
            constexpr float H = 62.f;
            rec(v, x, y, w, H, color::procFondo, color::procBorde, -1.f);
            txt(v, fuente_, nombre, 17, color::procTexto, x + 18.f, y + 22.f, 0, true);
            txt(v, fuente_, descripcion, 12, color::etiquetaFila, x + 18.f, y + 44.f);

            rec(v, x + w - 62.f, y + H / 2.f - 18.f, 44.f, 36.f, color::nuevoFondo, color::nuevoBorde, -1.5f);
            txt(v, fuente_, tecla, 20, color::nuevoTexto, x + w - 40.f, y + H / 2.f, 1, true);
        }
};

class PantallaConfig
{
    public:
        enum class Resultado
        {
            Nada,
            Atras,
            Iniciar
        };

        explicit PantallaConfig(const sf::Font& fuente) : fuente_(fuente)
        {
            sincronizar();
        }

        void abrir(Metodo m)
        {
            cfg_.metodo = m;
            campo_ = 0;
            for (string& e : error_)
            {
                e.clear();
            }
        }

        ConfigSim config() const
        {
            return cfg_;
        }

        Resultado manejarTecla(sf::Keyboard::Key tecla, bool shift)
        {
            using K = sf::Keyboard::Key;
            switch (tecla)
            {
                case K::Escape:   
                return Resultado::Atras;

                case K::Enter:    
                return validar() ? Resultado::Iniciar : Resultado::Nada;

                case K::Tab:      
                campo_ = shift ? (campo_ + 3) % 4 : (campo_ + 1) % 4;
                break;

                case K::Down:     
                campo_ = (campo_ + 1) % 4;
                break;

                case K::Up:       
                campo_ = (campo_ + 3) % 4;
                break;

                case K::Left:     
                ajustar(-1);
                break;

                case K::Right:    
                ajustar(+1);
                break;

                case K::Backspace:
                borrar();
                break;

                default:
                break;
            }
            return Resultado::Nada;
        }

        void manejarTexto(uint32_t unicode)
        {
            if (campo_ == 0 || unicode < '0' || unicode > '9')
            {
                return;
            }
            string& e = entrada_[campo_];
            const size_t maxLen = (campo_ == 2) ? 4 : 3;
            if (e == "0")
            {
                e.clear();
            }
            if (e.size() >= maxLen)
            {
                return;
            }
            e.push_back(static_cast<char>(unicode));
            error_[campo_].clear();
            actualizarValor(campo_);
        }

        void dibujar(sf::RenderTarget& v, float anchoVentana, float altoVentana, float tiempo) const
        {
            constexpr float CW = 620.f;
            constexpr float CH = 416.f;
            constexpr float ENC_H = 46.f;
            constexpr float FILA_H = 70.f;
            const float x = round((anchoVentana - CW) / 2.f);
            const float y = round((altoVentana - CH) / 2.f);

            rec(v, x, y, CW, CH, color::fondoPanel, color::bordePanel, -1.f);

            rec(v, x, y, CW, ENC_H, color::encabezado);
            txt(v, fuente_, "Configuracion", 18, color::tituloTexto, x + 28.f, y + ENC_H / 2.f, 0, true);
            const string nombre = nombreMetodo(cfg_.metodo);
            const float anchoNombre = txt(v, fuente_, nombre, 13, color::cicloTexto, x + CW - 28.f, y + ENC_H / 2.f, 2);
            sf::CircleShape punto(4.f);
            punto.setFillColor(color::puntoEntra);
            punto.setPosition({x + CW - 28.f - anchoNombre - 18.f, y + ENC_H / 2.f - 4.f});
            v.draw(punto);

            const char* etiquetas[4] =
            {
                "Tamaño de la memoria",
                "Cuanto del sistema (quantum)",
                "Tamaño maximo de proceso",
                "Cuanto maximo por proceso"
            };

            for (int i = 0; i < 4; i++)
            {
                const float ry = y + ENC_H + i * FILA_H;
                if (i > 0)
                {
                    rec(v, x, ry, CW, 1.f, color::separador);
                }

                const bool enfocado = (campo_ == i);
                const float yc = ry + 28.f;
                txt(v, fuente_, etiquetas[i], 14, enfocado ? color::tituloTexto : color::etiquetaFila, x + 28.f, yc, 0, enfocado);

                const float cx = x + 290.f;
                if (i == 0)
                {
                    dibujarMemoria(v, cx, yc, enfocado);
                }
                else
                {
                    dibujarNumero(v, i, cx, yc, enfocado, tiempo);
                }

                string pista;
                if (i == 0)
                {
                    pista = to_string(cfg_.memKB) + " KB en total";
                }
                else if (i == 2)
                {
                    pista = "Entre 32 y " + to_string(cfg_.memKB) + " KB, no puede superar la memoria";
                }
                else
                {
                    pista = "Entre 1 y 100";
                }
                const bool hayError = !error_[i].empty();
                txt(v, fuente_, hayError ? error_[i] : pista, 12,
                    hayError ? color::rojoTexto : color::etiqueta, cx, ry + 56.f);
            }

            const float yf = y + ENC_H + 4 * FILA_H;
            rec(v, x, yf, CW, 1.f, color::separador);

            const float yb = yf + 24.f;
            rec(v, x + 28.f, yb, 150.f, 38.f, color::fondoBarra, color::bordePanel, -1.f);
            fichaTecla(v, fuente_, "Esc", x + 40.f, yb + 19.f, 44.f);
            txt(v, fuente_, "Atras", 14, color::etiquetaFila, x + 96.f, yb + 19.f);

            rec(v, x + CW - 28.f - 270.f, yb, 270.f, 38.f, color::procFondo, color::procBorde, -1.f);
            fichaTecla(v, fuente_, "Enter", x + CW - 28.f - 258.f, yb + 19.f, 56.f);
            txt(v, fuente_, "Iniciar simulacion", 14, color::procTexto, x + CW - 28.f - 190.f, yb + 19.f, 0, true);

            txt(v, fuente_, "Tab o Arriba/Abajo: cambiar de campo     Izq/Der: cambiar valor     Escribe los numeros",
                12, color::etiqueta, x + CW / 2.f, yb + 62.f, 1);
        }

    private:
        const sf::Font& fuente_;
        ConfigSim cfg_;
        int campo_ = 0;
        string entrada_[4];
        string error_[4];

        static int aEntero(const string& s)
        {
            return s.empty() ? 0 : stoi(s);
        }

        int& valor(int campo)
        {
            if (campo == 1)
            {
                return cfg_.quantum;
            }
            if (campo == 2)
            {
                return cfg_.tamMax;
            }
            return cfg_.cuantoMax;
        }

        void sincronizar()
        {
            entrada_[1] = to_string(cfg_.quantum);
            entrada_[2] = to_string(cfg_.tamMax);
            entrada_[3] = to_string(cfg_.cuantoMax);
        }

        void actualizarValor(int campo)
        {
            valor(campo) = aEntero(entrada_[campo]);
        }

        void ajustar(int delta)
        {
            error_[campo_].clear();
            if (campo_ == 0)
            {
                const int opciones[3] = {1024, 4096, 8192};
                int idx = 1;
                for (int k = 0; k < 3; k++)
                {
                    if (opciones[k] == cfg_.memKB)
                    {
                        idx = k;
                    }
                }
                idx = clamp(idx + delta, 0, 2);
                cfg_.memKB = opciones[idx];
                if (cfg_.tamMax > cfg_.memKB)
                {
                    cfg_.tamMax = cfg_.memKB;
                }
                sincronizar();
                error_[2].clear();
            }
                else if (campo_ == 2)
                {
                    cfg_.tamMax = clamp(cfg_.tamMax + delta * 32, 32, cfg_.memKB);
                    sincronizar();
                }
                else
                {
                    int& v = valor(campo_);
                    v = clamp(v + delta, 1, 100);
                    sincronizar();
                }
        }

        void borrar()
        {
            if (campo_ == 0)
            {
                return;
            }
            string& e = entrada_[campo_];
            if (!e.empty())
            {
                e.pop_back();
            }
            error_[campo_].clear();
            actualizarValor(campo_);
        }

        bool validar()
        {
            for (string& e : error_)
            {
                e.clear();
            }
            int primero = -1;

            if (cfg_.quantum < 1 || cfg_.quantum > 100)
            {
                error_[1] = "Debe estar entre 1 y 100";
                if (primero < 0)
                {
                    primero = 1;
                }
            }
            if (cfg_.tamMax < 32 || cfg_.tamMax > cfg_.memKB)
            {
                error_[2] = "Debe estar entre 32 y " + to_string(cfg_.memKB) + " KB (no puede superar la memoria)";
                if (primero < 0)
                {
                    primero = 2;
                }
            }
            if (cfg_.cuantoMax < 1 || cfg_.cuantoMax > 100)
            {
                error_[3] = "Debe estar entre 1 y 100";
                if (primero < 0)
                {
                    primero = 3;
                }
            }
            if (primero >= 0)
            {
                campo_ = primero;
            }
            return primero < 0;
        }

        void dibujarMemoria(sf::RenderTarget& v, float x, float yc, bool enfocado) const
        {
            const int opciones[3] = {1024, 4096, 8192};
            const char* nombres[3] = {"1 MB", "4 MB", "8 MB"};
            for (int k = 0; k < 3; k++)
            {
                const float bx = x + k * 84.f;
                const bool elegido = (opciones[k] == cfg_.memKB);
                if (elegido)
                {
                    rec(v, bx, yc - 16.f, 76.f, 32.f, color::procFondo,
                        enfocado ? color::nuevoBorde : color::procBorde, enfocado ? -2.f : -1.f);
                }
                else
                {
                    rec(v, bx, yc - 16.f, 76.f, 32.f, color::fondoBarra, color::bordePanel, -1.f);
                }
                txt(v, fuente_, nombres[k], 13, elegido ? color::procTexto : color::etiquetaFila, bx + 38.f, yc, 1);
            }
        }

        void dibujarNumero(sf::RenderTarget& v, int campo, float x, float yc, bool enfocado, float tiempo) const
        {
            const bool tamano = (campo == 2);
            const float anchoValor = tamano ? 110.f : 90.f;
            const bool hayError = !error_[campo].empty();

            float vx = x;
            if (!tamano)
            {
                rec(v, x, yc - 16.f, 30.f, 32.f, color::encabezado, color::bordePanel, -1.f);
                txt(v, fuente_, "<", 15, color::tituloTexto, x + 15.f, yc, 1, true);
                vx = x + 36.f;
            }

            sf::Color borde = enfocado ? color::nuevoBorde : color::bordePanel;
            if (hayError)
            {
                borde = color::rojoTexto;
            }
            rec(v, vx, yc - 16.f, anchoValor, 32.f, color::fondoBarra, borde, enfocado || hayError ? -2.f : -1.f);

            const string& e = entrada_[campo];
            const float cx = vx + anchoValor / 2.f;
            const float ancho = txt(v, fuente_, e, 15, color::tituloTexto, cx, yc, 1);
            if (enfocado && fmod(tiempo, 1.f) < 0.55f)
            {
                rec(v, cx + ancho / 2.f + 2.f, yc - 9.f, 1.5f, 18.f, color::nuevoBorde);
            }

            if (tamano)
            {
                txt(v, fuente_, "KB", 13, color::etiqueta, vx + anchoValor + 12.f, yc);
            }
            else
            {
                const float bx = vx + anchoValor + 6.f;
                rec(v, bx, yc - 16.f, 30.f, 32.f, color::encabezado, color::bordePanel, -1.f);
                txt(v, fuente_, ">", 15, color::tituloTexto, bx + 15.f, yc, 1, true);
            }
        }
};

struct FilaVisual
{
    PCB pcb;
    sf::Vector2f pos;
    deque<sf::Vector2f> camino;
    bool atendiendo = false;
    float brillo = 0.f;
    float t = 0.f;
};

class VistaRR
{
    private:
        float x_, y_, ancho_, alto_;
        float pilaX_, pilaY_, pilaW_, pilaH_;
        float margenFila_ = 8.f;
        float filaW_;
        float carrilX_;

        vector<FilaVisual> filas_;
        vector<FilaVisual> saliendo_;
        float tDicho_ = 0.f;
        bool dichoRojo_ = false;
        string dichoGato_;

        float altoFila() const
        {
            return clamp((pilaH_ - 2.f * margenFila_) / max<int>(1, static_cast<int>(filas_.size())), 20.f, 52.f);
        }

        sf::Vector2f lugar(size_t i) const
        {
            return {pilaX_ + margenFila_, pilaY_ + margenFila_ + i * altoFila() + 3.f};
        }

        static bool moverHacia(sf::Vector2f& p, sf::Vector2f destino, float paso)
        {
            sf::Vector2f d = destino - p;
            float dist = hypot(d.x, d.y);
            p = dist <= paso ? destino : p + d / dist * paso;
            return dist <= paso;
        }

        void texto(sf::RenderTarget& w, const sf::Font& f, const string& s, unsigned tam, sf::Vector2f pos, sf::Color color, bool centrado = false) const
        {
            sf::Text t(f, sf::String::fromUtf8(s.begin(), s.end()), tam);
            sf::FloatRect b = t.getLocalBounds();
            if (centrado)
            {
                t.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f});
            }
            t.setFillColor(color);
            t.setPosition(pos);
            w.draw(t);
        }

        void caja(sf::RenderTarget& w, sf::Vector2f pos, sf::Vector2f tam, sf::Color relleno, sf::Color borde, float grosor) const
        {
            sf::RectangleShape r(tam);
            r.setPosition(pos);
            r.setFillColor(relleno);
            r.setOutlineThickness(grosor);
            r.setOutlineColor(borde);
            w.draw(r);
        }

        void circulo(sf::RenderTarget& w, sf::Vector2f pos, float radio, sf::Color relleno, float grosor = 0.f, float escalaY = 1.f) const
        {
            sf::CircleShape c(radio);
            c.setOrigin({radio, radio});
            c.setScale({1.f, escalaY});
            c.setPosition(pos);
            c.setFillColor(relleno);
            c.setOutlineThickness(grosor);
            c.setOutlineColor(color::gatoTrazo);
            w.draw(c);
        }

        void poligono(sf::RenderTarget& w, const vector<sf::Vector2f>& pts, sf::Color relleno, sf::Color borde = color::gatoTrazo, float grosor = 0.f) const
        {
            sf::ConvexShape p(pts.size());
            for (size_t i = 0; i < pts.size(); i++)
            {
                p.setPoint(i, pts[i]);
            }
            p.setFillColor(relleno);
            p.setOutlineThickness(grosor);
            p.setOutlineColor(borde);
            w.draw(p);
        }

        void trazo(sf::RenderTarget& w, const vector<sf::Vector2f>& pts, sf::Color c = color::gatoTrazo) const
        {
            for (sf::Vector2f d : {sf::Vector2f{0.f, 0.f}, sf::Vector2f{1.f, 0.f}, sf::Vector2f{0.f, 1.f}})
            {
                sf::VertexArray va(sf::PrimitiveType::LineStrip);
                for (sf::Vector2f p : pts)
                {
                    va.append(sf::Vertex{p + d, c});
                }
                w.draw(va);
            }
        }

        void dibujarFila(sf::RenderTarget& w, const sf::Font& font, const PCB& p, sf::Vector2f pos, sf::Color relleno, uint8_t alfa) const
        {
            float alto = altoFila();
            relleno.a = alfa;
            sf::Color borde = color::procBorde;
            sf::Color letra = color::procTexto;
            borde.a = letra.a = alfa;
            caja(w, pos, {filaW_, alto - 6.f}, relleno, borde, 1.5f);
            texto(w, font, p.aTexto(), static_cast<unsigned>(clamp(alto * 0.40f, 12.f, 20.f)), pos + sf::Vector2f{filaW_ / 2.f, (alto - 6.f) / 2.f}, letra, true);
        }

        void dibujarGato(sf::RenderTarget& w, const sf::Font& font, sf::Vector2f c) const
        {
            vector<sf::Vector2f> cola;
            for (int i = 0; i <= 20; i++)
            {
                cola.push_back({c.x + 34.f + 48.f * i / 20.f, c.y + 100.f - 26.f * i / 20.f + sin(i * 0.3f) * 8.f * i / 20.f});
            }
            trazo(w, cola, color::etiqueta);
            circulo(w, {c.x, c.y + 72.f}, 42.f, color::gatoCuerpo, 2.5f);
            for (float dx : {-19.f, 19.f})
            {
                circulo(w, {c.x + dx, c.y + 112.f}, 10.f, color::gatoCuerpo, 2.f, 0.7f);
            }
            for (float lado : {-1.f, 1.f})
            {
                poligono(w, {{c.x + lado * 44.f, c.y - 18.f}, {c.x + lado * 38.f, c.y - 56.f}, {c.x + lado * 8.f,  c.y - 42.f}}, color::gatoCuerpo, color::gatoTrazo, 2.5f);
            }
            circulo(w, c, 48.f, color::gatoCuerpo, 2.5f);
            for (float lado : {-1.f, 1.f})
            {
                circulo(w, {c.x + lado * 17.f, c.y - 7.f}, 4.5f, color::gatoTrazo);
                circulo(w, {c.x + lado * 29.f, c.y + 14.f}, 6.f, sf::Color(color::gatoRosa.r, color::gatoRosa.g, color::gatoRosa.b, 120));
                for (int k = 0; k < 3; k++)
                {
                    trazo(w, { {c.x + lado * 26.f, c.y + 7.f + k * 6.f}, {c.x + lado * 66.f, c.y + k * 15.f}}, color::etiqueta);
                }
            }
            circulo(w, {c.x, c.y + 6.f}, 3.2f, color::gatoRosa);
            trazo(w, { {c.x - 11.f, c.y + 13.f}, {c.x - 5.5f, c.y + 18.f}, {c.x, c.y + 13.f}, {c.x + 5.5f, c.y + 18.f}, {c.x + 11.f, c.y + 13.f}});

            if (tDicho_ > 0.f)
            {
                sf::Color colBorde = dichoRojo_ ? color::rojoTexto : color::bordePanel;
                sf::Color colTexto = dichoRojo_ ? color::rojoTexto : color::tituloTexto;
                sf::Text medir(font, sf::String::fromUtf8(dichoGato_.begin(), dichoGato_.end()), 14);
                float anchoGlobo = medir.getLocalBounds().size.x + 22.f;
                sf::Vector2f pos = {c.x - anchoGlobo / 2.f, c.y - 102.f};

                poligono(w, {{c.x - 6.f, pos.y + 30.f}, {c.x + 6.f, pos.y + 30.f}, {c.x, pos.y + 44.f}}, color::fondoBarra, colBorde, 1.5f);
                caja(w, pos, {anchoGlobo, 30.f}, color::fondoBarra, colBorde, 1.5f);
                texto(w, font, dichoGato_, 14, pos + sf::Vector2f{anchoGlobo / 2.f, 15.f}, colTexto, true);
            }
        }

    public:
        VistaRR(float x, float y, float ancho, float alto) : x_(x), y_(y), ancho_(ancho), alto_(alto)
        {
            pilaW_ = 230.f;
            pilaH_ = 360.f;
            pilaX_ = x_ + (ancho_ - pilaW_) / 2.f - 10.f;
            pilaY_ = y_ + 95.f;
            filaW_ = pilaW_ - 2.f * margenFila_;
            carrilX_ = x_ + 22.f;
        }

        void reiniciar()
        {
            filas_.clear();
            saliendo_.clear();
            tDicho_ = 0.f;
            dichoGato_.clear();
        }

        void decir(const string& s, bool rojo = false)
        {
            dichoGato_ = s;
            dichoRojo_ = rojo;
            tDicho_ = 2.0f;
        }

        void alEntrarProceso(const PCB& listo)
        {
            filas_.push_back({listo, {pilaX_ + pilaW_ + 30.f, pilaY_ + pilaH_ - 20.f}, {}, false, 1.f, 0.f});
            decir("Entra P" + to_string(listo.id) + " " + listo.aTexto());
        }

        void alEsperarProceso(const PCB& listo)
        {
            decir("Sin espacio P" + to_string(listo.id) + ", espera", true);
        }

        void alAtenderTurno(const Turno& t)
        {
            if (filas_.empty())
            {
                return;
            }
            FilaVisual f = filas_.front();
            filas_.erase(filas_.begin());
            f.pcb = t.despues;

            if (t.termino)
            {
                saliendo_.push_back(f);
                decir("Termina P" + to_string(t.despues.id));
            }
            else
            {
                f.camino.clear();
                f.camino.push_back({carrilX_, f.pos.y});
                filas_.push_back(f);
                filas_.back().camino.push_back({carrilX_, lugar(filas_.size() - 1).y});
            }
        }

        void actualizar(float dt)
        {
            if (tDicho_ > 0.f)
            {
                tDicho_ -= dt;
            }

            for (size_t i = 0; i < filas_.size(); i++)
            {
                filas_[i].atendiendo = (i == 0 && filas_[i].camino.empty());
            }

            constexpr float paso = 750.f;
            for (size_t i = 0; i < filas_.size(); i++)
            {
                FilaVisual& f = filas_[i];
                sf::Vector2f destino = f.camino.empty() ? lugar(i) : f.camino.front();
                if (moverHacia(f.pos, destino, paso * dt) && !f.camino.empty())
                {
                    f.camino.pop_front();
                }
                f.brillo = max(0.f, f.brillo - dt * 0.9f);
            }

            for (FilaVisual& s : saliendo_)
            {
                s.t += dt;
                s.pos.x += 160.f * dt;
            }
            saliendo_.erase( remove_if(saliendo_.begin(), saliendo_.end(), [](const FilaVisual& s) { return s.t > 1.0f; }), saliendo_.end());
        }

        void dibujar(sf::RenderTarget& w, const sf::Font& font) const
        {
            caja(w, {x_, y_}, {ancho_, alto_}, color::fondoPanel, color::bordePanel, -1.f);

            constexpr float ENC_H = 36.f;
            caja(w, {x_, y_}, {ancho_, ENC_H}, color::encabezado, sf::Color::Transparent, 0.f);
            caja(w, {x_, y_ + ENC_H}, {ancho_, 1.f}, color::separador, sf::Color::Transparent, 0.f);

            texto(w, font, "Cola Round Robin", 15, {x_ + 14.f, y_ + 9.f}, color::tituloTexto);
            
            caja(w, {pilaX_ + (pilaW_ - 90.f) / 2.f, pilaY_ - 36.f}, {90.f, 36.f}, color::encabezado, color::bordePanel, 1.5f);
            texto(w, font, "RR", 20, {pilaX_ + pilaW_ / 2.f, pilaY_ - 18.f}, color::tituloTexto, true);

            caja(w, {pilaX_, pilaY_}, {pilaW_, pilaH_}, color::fondoBarra, color::bordePanel, 2.f);

            float yA = pilaY_ + 22.f, yB = pilaY_ + pilaH_ - 22.f;
            trazo(w, {{pilaX_ - 5.f, yA}, {pilaX_ - 20.f, yA + 20.f}, {pilaX_ - 20.f, yB - 20.f}, {pilaX_ - 5.f, yB}}, color::flecha);
            poligono(w, {{pilaX_ - 3.f, yB + 2.f}, {pilaX_ - 16.f, yB - 2.f}, {pilaX_ - 6.f, yB - 13.f}}, color::flecha, color::flecha);

            for (const FilaVisual& f : filas_)
            {
                sf::Color col = f.atendiendo ? color::procFondoAtt : mezclar(color::procFondo, color::procClaro, f.brillo);
                dibujarFila(w, font, f.pcb, f.pos, col, 255);
            }

            for (const FilaVisual& s : saliendo_)
            {
                dibujarFila(w, font, s.pcb, s.pos, color::rojoSalida,
                            static_cast<uint8_t>(255.f * max(0.f, 1.f - s.t / 1.0f)));
            }

            if (filas_.empty())
            {
                texto(w, font, "(cola vacia)", 16, {pilaX_ + pilaW_ / 2.f, pilaY_ + pilaH_ / 2.f}, color::etiqueta, true);
            }
            else
            {
                bool atiende = filas_.front().atendiendo;
                float mitad = altoFila() / 2.f - 10.f;
                texto(w, font, atiende ? "<- CPU" : "<- frente", 13, {pilaX_ + pilaW_ + 8.f, lugar(0).y + mitad}, atiende ? color::puntoEntra : color::etiqueta);
                if (filas_.size() > 1)
                {
                    texto(w, font, "<- final", 13,
                        {pilaX_ + pilaW_ + 8.f, lugar(filas_.size() - 1).y + mitad}, color::etiqueta);
                }
            }

            dibujarGato(w, font, {x_ + ancho_ / 2.f, y_ + alto_ - 145.f});
        }
};

}

struct Simulacion
{
    ui::ConfigSim cfg;
    Memoria mem;
    PlanificadorRR rr;
    GeneradorProcesos gen;
    int ciclo = 0;

    ui::DatosPanel datosPanel;
    ui::DatosEstadisticas stats;

    explicit Simulacion(const ui::ConfigSim& c) : cfg(c), mem(c.memKB, c.metodo, 32), rr(c.quantum), gen(c.tamMax, c.cuantoMax, 32, random_device{}())
    {
        PCB inicial = gen.verListo();
        datosPanel.ajuste = (c.metodo == Metodo::MEJOR_AJUSTE) ? ui::Ajuste::Mejor : ui::Ajuste::Peor;
        datosPanel.enEspera = ui::Tarjeta{inicial.id, inicial.tamanio, inicial.cuanto};

        stats.metodo = ui::nombreMetodo(c.metodo);
        stats.memKB = c.memKB;
        stats.quantum = c.quantum;
        stats.tamMax = c.tamMax;
        stats.cuantoMax = c.cuantoMax;
    }

    optional<ui::Tarjeta> predecirHuecoDestino(int tamNecesario) const
    {
        int elegido = -1;
        for (const Bloque& b : mem.getBloques())
        {
            if (b.ID != 0 || b.tamanio < tamNecesario)
            {
                continue;
            }
            if (elegido == -1)
            {
                elegido = b.tamanio;
            }
            else if (mem.getTipo() == Metodo::MEJOR_AJUSTE && b.tamanio < elegido)
            {
                elegido = b.tamanio;
            }
            else if (mem.getTipo() == Metodo::PEOR_AJUSTE && b.tamanio > elegido)
            {
                elegido = b.tamanio;
            }
        }
        if (elegido == -1)
        {
            return nullopt;
        }
        return ui::Tarjeta{0, elegido, 0};
    }

    void registrarCondensacion(ui::DatosPanel& dp) const
    {
        const auto& lista = mem.getBloques();
        vector<ui::Tarjeta> racha;
        for (const Bloque& b : lista)
        {
            if (b.ID == 0)
            {
                racha.push_back(ui::Tarjeta{0, b.tamanio, 0});
            }
            else
            {
                if (racha.size() >= 2 && dp.huecosUnidos.empty())
                {
                    dp.huecosUnidos = racha;
                    int suma = 0;
                    for (const auto& h : racha) suma += h.tamanio;
                    dp.huecoResultante = ui::Tarjeta{0, suma, 0};
                }
                racha.clear();
            }
        }
        if (racha.size() >= 2 && dp.huecosUnidos.empty())
        {
            dp.huecosUnidos = racha;
            int suma = 0;
            for (const auto& h : racha)
            {
                suma += h.tamanio;
            }
            dp.huecoResultante = ui::Tarjeta{0, suma, 0};
        }
    }

    void paso(ui::VistaRR& vistaRR)
    {
        ciclo++;
        ui::DatosPanel dp;
        dp.ciclo = ciclo;
        dp.ajuste = (mem.getTipo() == Metodo::MEJOR_AJUSTE) ? ui::Ajuste::Mejor : ui::Ajuste::Peor;

        PCB listo = gen.verListo();
        auto huecoPrevio = predecirHuecoDestino(listo.tamanio);
        bool entro = mem.asignar(listo.id, listo.tamanio, listo.cuanto);

        if (!entro)
        {
            registrarCondensacion(dp);
            mem.condensar();
            huecoPrevio = predecirHuecoDestino(listo.tamanio);
            entro = mem.asignar(listo.id, listo.tamanio, listo.cuanto);
        }

        if (entro)
        {
            dp.entra = ui::Tarjeta{listo.id, listo.tamanio, listo.cuanto};
            dp.huecoDestino = huecoPrevio;
            rr.agregar(listo);
            vistaRR.alEntrarProceso(listo);
            gen.tomarListo();

            stats.admitidos++;
            stats.cicloEntrada[listo.id] = ciclo;
        }
        else
        {
            vistaRR.alEsperarProceso(listo);
            stats.ciclosEspera++;
        }

        PCB siguiente = gen.verListo();
        dp.enEspera = ui::Tarjeta{siguiente.id, siguiente.tamanio, siguiente.cuanto};

        if (!rr.vacia())
        {
            Turno t = rr.atender();
            mem.actualizarcuanto(t.antes.id, t.consumido);
            vistaRR.alAtenderTurno(t);

            if (t.termino)
            {
                dp.descargado = ui::Tarjeta{t.despues.id, t.despues.tamanio, 0};
                mem.liberar(t.despues.id);
                registrarCondensacion(dp);
                mem.condensar();

                stats.terminados++;
                stats.sumaAtencion += ciclo - stats.cicloEntrada[t.despues.id] + 1;
                stats.cicloEntrada.erase(t.despues.id);
            }
        }

        stats.ciclos = ciclo;
        stats.sumaOcupacion += mem.ocupacionPorcentaje();
        datosPanel = dp;
    }
};

static bool cargarFuenteSistema(sf::Font& fuente)
{
    const vector<string> rutas = { "fuente.ttf", "assets/fuente.ttf", "C:/Windows/Fonts/segoeui.ttf", "C:/Windows/Fonts/consola.ttf", "C:/Windows/Fonts/arial.ttf", "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"};
    for (const string& r : rutas)
    {
        error_code ec;
        if (filesystem::exists(r, ec) && fuente.openFromFile(r))
        {
            return true;
        }
    }
    return false;
}

enum class Pantalla
{
    Inicio,
    Configuracion,
    Simulacion
};

int main()
{
    sf::Font fuente;
    if (!cargarFuenteSistema(fuente))
    {
        cerr << "No se pudo cargar ninguna fuente del sistema.\n";
        return 1;
    }

    constexpr float MARGEN = 18.f;
    constexpr float GAP_COL = 18.f;
    constexpr float ANCHO_IZQ = ui::PanelProcesos::ANCHO;
    constexpr float ALTO_MEMORIA = 500.f;
    constexpr float ALTO_PROCESOS = ui::PanelProcesos::ALTO;
    constexpr float ALTO_COLUMNA = ALTO_MEMORIA + 14.f + ALTO_PROCESOS;

    constexpr float ANCHO_CENTRO = 384.f;
    constexpr float ANCHO_DER = 420.f;
    constexpr float ALTO_AYUDA = 22.f;

    const unsigned ANCHO_VENTANA = static_cast<unsigned>( MARGEN + ANCHO_IZQ + GAP_COL + ANCHO_CENTRO + GAP_COL + ANCHO_DER + MARGEN
    );
    const unsigned ALTO_VENTANA = static_cast<unsigned>( MARGEN + ALTO_COLUMNA + 12.f + ALTO_AYUDA + MARGEN
    );

    sf::RenderWindow ventana(sf::VideoMode({ANCHO_VENTANA, ALTO_VENTANA}), "Simulador de Sistema Operativo");
    ventana.setFramerateLimit(60);

    constexpr float X_IZQ = MARGEN;
    constexpr float X_CENTRO = X_IZQ + ANCHO_IZQ + GAP_COL;
    constexpr float X_DER = X_CENTRO + ANCHO_CENTRO + GAP_COL;

    ui::PanelMemoria panelMemoria(fuente);
    ui::PanelProcesos panelProcesos(fuente);
    panelProcesos.setPosicion({X_IZQ, MARGEN + ALTO_MEMORIA + 14.f});

    ui::PanelEstadisticas panelEstadisticas(X_CENTRO, MARGEN, ANCHO_CENTRO, ALTO_COLUMNA);
    ui::VistaRR vistaRR(X_DER, MARGEN, ANCHO_DER, ALTO_COLUMNA);

    ui::PantallaInicio pantallaInicio(fuente);
    ui::PantallaConfig pantallaConfig(fuente);

    Pantalla pantalla = Pantalla::Inicio;
    optional<Simulacion> sim;         

    int msPausa = 1000;
    sf::Clock relojCiclo;
    sf::Clock relojDelta;
    sf::Clock relojUI;

    sf::Text ayuda(fuente, "Clic en [-] / [+] o teclas [-] / [+] para cambiar velocidad    [M] Cambiar Mejor / Peor ajuste    [R] Reiniciar    [ESC] Salir", 13 );
    ayuda.setFillColor(ui::color::etiqueta);
    ayuda.setPosition({MARGEN, MARGEN + ALTO_COLUMNA + 12.f});

    auto actualizarTitulo = [&]()
    {
        string t = "Simulador SO";
        if (pantalla == Pantalla::Simulacion && sim)
        {
            t += " | ";
            t += (sim->mem.getTipo() == Metodo::MEJOR_AJUSTE) ? "Mejor Ajuste" : "Peor Ajuste";
            t += " | Ciclo " + to_string(sim->ciclo);
            t += " | Velocidad: " + to_string(msPausa) + " ms";
        }
        ventana.setTitle(t);
    };
    actualizarTitulo();

    auto iniciarSimulacion = [&](const ui::ConfigSim& c)
    {
        sim.emplace(c);
        vistaRR.reiniciar();
        panelProcesos.actualizar(sim->datosPanel);
        relojCiclo.restart();
        pantalla = Pantalla::Simulacion;
        actualizarTitulo();
    };

    while (ventana.isOpen())
    {
        float dt = min(relojDelta.restart().asSeconds(), 0.1f);

        while (const optional evento = ventana.pollEvent())
        {
            if (evento->is<sf::Event::Closed>())
            {
                ventana.close();
            }
            else if (const auto* clic = evento->getIf<sf::Event::MouseButtonPressed>())
            {
                if (pantalla == Pantalla::Simulacion && clic->button == sf::Mouse::Button::Left)
                {
                    sf::Vector2f posClic{static_cast<float>(clic->position.x), static_cast<float>(clic->position.y)};
                    if (panelEstadisticas.manejarClic(posClic, msPausa))
                    {
                        actualizarTitulo();
                    }
                }
            }
            else if (const auto* texto = evento->getIf<sf::Event::TextEntered>())
            {
                if (pantalla == Pantalla::Configuracion)
                {
                    pantallaConfig.manejarTexto(texto->unicode);
                }
            }
            else if (const auto* tecla = evento->getIf<sf::Event::KeyPressed>())
            {
                if (pantalla == Pantalla::Inicio)
                {
                    if (tecla->code == sf::Keyboard::Key::Escape)
                    {
                        ventana.close();
                    }
                    else if (auto metodo = pantallaInicio.eleccion(tecla->code))
                    {
                        pantallaConfig.abrir(*metodo);
                        pantalla = Pantalla::Configuracion;
                        actualizarTitulo();
                    }
                }
                else if (pantalla == Pantalla::Configuracion)
                {
                    auto r = pantallaConfig.manejarTecla(tecla->code, tecla->shift);
                    if (r == ui::PantallaConfig::Resultado::Atras) 
                    {
                        pantalla = Pantalla::Inicio;
                        actualizarTitulo();
                    }
                    else if (r == ui::PantallaConfig::Resultado::Iniciar)
                    {
                        msPausa = 1000;
                        iniciarSimulacion(pantallaConfig.config());
                    }
                }
                else if (sim)
                {
                    if (tecla->code == sf::Keyboard::Key::Escape)
                    {
                        ventana.close();
                    }
                    else if (tecla->code == sf::Keyboard::Key::M)
                    {
                        ui::ConfigSim c = sim->cfg;
                        if(sim->cfg.metodo == Metodo::MEJOR_AJUSTE)
                        {
                            c.metodo = Metodo::PEOR_AJUSTE;
                        }
                        else
                        {
                            c.metodo = Metodo::MEJOR_AJUSTE;

                        }
                        iniciarSimulacion(c);
                    }
                    else if (tecla->code == sf::Keyboard::Key::R)
                    {
                        ui::ConfigSim c = sim->cfg;
                        iniciarSimulacion(c);
                    } 
                    else if (tecla->code == sf::Keyboard::Key::Hyphen || tecla->code == sf::Keyboard::Key::Subtract)
                    {
                        ui::PanelEstadisticas::ajustarVelocidad('-', msPausa);
                        actualizarTitulo();
                    }
                    else if (tecla->code == sf::Keyboard::Key::Equal || tecla->code == sf::Keyboard::Key::Add)
                    {
                        ui::PanelEstadisticas::ajustarVelocidad('+', msPausa);
                        actualizarTitulo();
                    }
                }
            }
        }

        if (pantalla == Pantalla::Simulacion && sim)
        {
            if (relojCiclo.getElapsedTime().asMilliseconds() >= msPausa)
            {
                sim->paso(vistaRR);
                panelProcesos.actualizar(sim->datosPanel);
                relojCiclo.restart();
                actualizarTitulo();
            }
            vistaRR.actualizar(dt);
        }

        sf::Vector2i mousePx = sf::Mouse::getPosition(ventana);
        sf::Vector2f posRaton{static_cast<float>(mousePx.x), static_cast<float>(mousePx.y)};
        bool izqPresionado = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);

        sf::VertexArray fondo(sf::PrimitiveType::TriangleStrip, 4);
        fondo[0] = sf::Vertex{{0.f, 0.f}, ui::color::fondoArriba};
        fondo[1] = sf::Vertex{{0.f, static_cast<float>(ALTO_VENTANA)}, ui::color::fondoAbajo};
        fondo[2] = sf::Vertex{{static_cast<float>(ANCHO_VENTANA), 0.f}, ui::color::fondoArriba};
        fondo[3] = sf::Vertex{{static_cast<float>(ANCHO_VENTANA), static_cast<float>(ALTO_VENTANA)}, ui::color::fondoAbajo};

        ventana.clear();
        ventana.draw(fondo);

        if (pantalla == Pantalla::Inicio)
        {
            pantallaInicio.dibujar(ventana, static_cast<float>(ANCHO_VENTANA), static_cast<float>(ALTO_VENTANA));
        }
        else if (pantalla == Pantalla::Configuracion)
        {
            pantallaConfig.dibujar(ventana, static_cast<float>(ANCHO_VENTANA), static_cast<float>(ALTO_VENTANA), relojUI.getElapsedTime().asSeconds());
        }
        else if (sim)
        {
            panelMemoria.dibujar(ventana, sim->mem.getBloques(), X_IZQ, MARGEN, ANCHO_IZQ, ALTO_MEMORIA);
            panelProcesos.dibujar(ventana);
            panelEstadisticas.dibujar(ventana, fuente, sim->stats, msPausa, posRaton, izqPresionado);
            vistaRR.dibujar(ventana, fuente);
            ventana.draw(ayuda);
        }
        ventana.display();
    }

    return 0;
}