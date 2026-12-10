#include <iostream>
#include <string>
#include <vector>

#include <SFML/Graphics.hpp>

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <optional>

namespace ui {

struct Tarjeta {
    int id = 0;
    int tamanio = 0;
    int cuanto = 0;
};

enum class Ajuste { Mejor, Peor };

struct DatosPanel {
    int ciclo = 0;
    Ajuste ajuste = Ajuste::Mejor;

    std::optional<Tarjeta> enEspera;

    std::optional<Tarjeta> entra;
    std::optional<Tarjeta> huecoDestino;

    std::optional<Tarjeta> descargado;

    std::vector<Tarjeta> huecosUnidos;
    std::optional<Tarjeta> huecoResultante;
};

namespace color {
inline const sf::Color fondoPanel   {0x0F, 0x23, 0x42};
inline const sf::Color bordePanel   {0x2A, 0x4A, 0x7F};
inline const sf::Color encabezado   {0x1E, 0x3A, 0x8A};
inline const sf::Color tituloTexto  {0xDB, 0xEA, 0xFE};
inline const sf::Color cicloTexto   {0x93, 0xB4, 0xE6};
inline const sf::Color separador    {0x1B, 0x35, 0x60};
inline const sf::Color etiqueta     {0x8F, 0xA9, 0xD3};
inline const sf::Color etiquetaFila {0xBB, 0xD1, 0xF2};
inline const sf::Color flecha       {0x6F, 0x93, 0xCC};
inline const sf::Color procFondo    {0x1D, 0x4E, 0xD8};
inline const sf::Color procBorde    {0x60, 0xA5, 0xFA};
inline const sf::Color procTexto    {0xEF, 0xF6, 0xFF};
inline const sf::Color huecoBorde   {0x5B, 0x7D, 0xB1};
inline const sf::Color huecoTexto   {0xA9, 0xC1, 0xE8};
inline const sf::Color nuevoFondo   {0x16, 0x34, 0x6B};
inline const sf::Color nuevoBorde   {0x7D, 0xD3, 0xFC};
inline const sf::Color nuevoTexto   {0xE0, 0xF2, 0xFE};
inline const sf::Color puntoEntra   {0x38, 0xBD, 0xF8};
inline const sf::Color puntoSale    {0xFB, 0xBF, 0x24};
inline const sf::Color puntoCondensa{0xA7, 0x8B, 0xFA};
}

class PanelProcesos {
public:
    static constexpr float ANCHO = 520.f;
    static constexpr float ALTO  = 248.f;

    
    bool cargarFuente(const std::string& rutaPreferida = "") {
        std::vector<std::string> candidatas;
        if (!rutaPreferida.empty()) candidatas.push_back(rutaPreferida);
        candidatas.insert(candidatas.end(), {
            "fuente.ttf",
            "assets/fuente.ttf",
            "../assets/fuente.ttf",
            "C:/Windows/Fonts/consola.ttf",
            "C:/Windows/Fonts/cour.ttf",
            "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf"});
        for (const std::string& ruta : candidatas) {
            std::error_code ec;
            if (!std::filesystem::exists(ruta, ec)) continue;
            if (fuente_.openFromFile(ruta)) {
                fuenteLista_ = true;
                return true;
            }
        }
        return false;
    }

    const sf::Font& fuente() const { return fuente_; }

    void setPosicion(sf::Vector2f p) { pos_ = p; }
    void setEscala(float e) { escala_ = std::max(0.25f, e); }
    sf::Vector2f tamano() const { return {ANCHO * escala_, ALTO * escala_}; }

  
    void actualizar(const DatosPanel& d) {

        const int idEspera = d.enEspera ? d.enEspera->id : -1;
        if (idEspera < 0 || idEspera != ultimoIdEspera_) {
            ciclosEspera_ = 0;
        } else if (d.ciclo == ultimoCiclo_ + 1) {
            ciclosEspera_++;
        } else if (d.ciclo != ultimoCiclo_) {
            ciclosEspera_ = 0;
        }
        ultimoIdEspera_ = idEspera;
        ultimoCiclo_ = d.ciclo;
        datos_ = d;
    }

    void dibujar(sf::RenderTarget& destino) const {
        if (!fuenteLista_) return;

        sf::RenderStates estados;
        estados.transform.translate(pos_);
        estados.transform.scale({escala_, escala_});
        const Lienzo l{destino, estados, fuente_};

        constexpr float ENC_H = 36.f;                 
        constexpr float SEC1 = ENC_H;               
        constexpr float SEC2 = ENC_H + 64.f;   
        constexpr float X0 = 14.f;                   
        constexpr float XC = 132.f;                 

        l.rect(0, 0, ANCHO, ALTO, color::fondoPanel);
        l.rect(0, 0, ANCHO, ENC_H, color::encabezado);
        l.texto("Procesos", X0, ENC_H / 2, 15, color::tituloTexto);
        const std::string ciclo = "Ciclo " + std::to_string(datos_.ciclo);
        l.texto(ciclo, ANCHO - X0 - l.ancho(ciclo, 13), ENC_H / 2, 13, color::cicloTexto);

        l.rect(0, SEC1, ANCHO, 1, color::separador);
        l.rect(0, SEC2, ANCHO, 1, color::separador);

        l.texto("Esperando entrar", X0, SEC1 + 16, 12, color::etiqueta);
        {
            const float yc = SEC1 + 44;
            float x = X0;
            if (datos_.enEspera) {
                x += l.tarjeta(*datos_.enEspera, Estilo::Proceso, x, yc) + 10;
                const std::string nota = "espera " + std::to_string(ciclosEspera_) + (ciclosEspera_ == 1 ? " ciclo" : " ciclos");
                l.texto(nota, x, yc, 12, color::etiqueta);
            } else {
                l.texto("Ninguno", x, yc, 12, color::etiqueta);
            }
        }

        l.texto("Eventos del ciclo", X0, SEC2 + 16, 12, color::etiqueta);
        const float fila1 = SEC2 + 44;
        const float fila2 = fila1 + 38;
        const float fila3 = fila2 + 38;
        l.etiquetaFila("Entrando",    color::puntoEntra,    X0, fila1);
        l.etiquetaFila("Descargando", color::puntoSale,     X0, fila2);
        l.etiquetaFila("Condensando", color::puntoCondensa, X0, fila3);

        dibujarEntrando(l, XC, fila1);
        dibujarDescargando(l, XC, fila2);
        dibujarCondensando(l, XC, fila3);

        l.rect(0, 0, ANCHO, ALTO, sf::Color::Transparent, color::bordePanel, -1.f);
    }

private:
    enum class Estilo { Proceso, Hueco, HuecoNuevo };

    struct Lienzo {
        sf::RenderTarget& destino;
        sf::RenderStates estados;
        const sf::Font& fuente;

        static sf::String utf8(const std::string& s) {
            return sf::String::fromUtf8(s.begin(), s.end());
        }

        void rect(float x, float y, float w, float h, sf::Color relleno,
                  sf::Color borde = sf::Color::Transparent, float grosor = 0.f) const {
            sf::RectangleShape r({w, h});
            r.setPosition({x, y});
            r.setFillColor(relleno);
            if (grosor != 0.f) {
                r.setOutlineColor(borde);
                r.setOutlineThickness(grosor);
            }
            destino.draw(r, estados);
        }

        float ancho(const std::string& s, unsigned tam) const {
            const sf::Text t(fuente, utf8(s), tam);
            const std::size_t n = t.getString().getSize();
            return t.findCharacterPos(n).x - t.findCharacterPos(0).x;
        }

        void texto(const std::string& s, float x, float yc, unsigned tam, sf::Color c) const {
            sf::Text t(fuente, utf8(s), tam);
            t.setFillColor(c);
            t.setPosition({std::round(x), std::round(yc - fuente.getLineSpacing(tam) / 2.f)});
            destino.draw(t, estados);
        }

        static std::string aTexto(const Tarjeta& t) {
            return "[" + std::to_string(t.id) + "," + std::to_string(t.tamanio) + "," +
                   std::to_string(t.cuanto) + "]";
        }

        float anchoTarjeta(const Tarjeta& t) const { return ancho(aTexto(t), 13) + 16.f; }

        void bordePunteado(float x, float y, float w, float h, sf::Color c) const {
            constexpr float DASH = 4.f, PASO = 7.f;
            for (float px = x; px < x + w; px += PASO) {
                const float len = std::min(DASH, x + w - px);
                rect(px, y, len, 1, c);
                rect(px, y + h - 1, len, 1, c);
            }
            for (float py = y; py < y + h; py += PASO) {
                const float len = std::min(DASH, y + h - py);
                rect(x, py, 1, len, c);
                rect(x + w - 1, py, 1, len, c);
            }
        }

        // Dibuja una tarjeta [id,tam,cuanto] y devuelve su ancho.
        float tarjeta(const Tarjeta& t, Estilo estilo, float x, float yc) const {
            constexpr float H = 24.f;
            const float w = anchoTarjeta(t);
            const float y = std::round(yc - H / 2.f);
            sf::Color txt;
            switch (estilo) {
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

        float flecha(float x, float yc) const {
            rect(x, std::round(yc) - 1.f, 13.f, 2.f, color::flecha);
            sf::ConvexShape punta(3);
            punta.setPoint(0, {x + 20.f, yc});
            punta.setPoint(1, {x + 12.f, yc - 5.f});
            punta.setPoint(2, {x + 12.f, yc + 5.f});
            punta.setFillColor(color::flecha);
            destino.draw(punta, estados);
            return 20.f;
        }

        float mas(float x, float yc) const {
            texto("+", x, yc, 15, color::flecha);
            return ancho("+", 15);
        }

        void etiquetaFila(const std::string& s, sf::Color punto, float x, float yc) const {
            sf::CircleShape c(4.f);
            c.setFillColor(punto);
            c.setPosition({x, yc - 4.f});
            destino.draw(c, estados);
            texto(s, x + 16.f, yc, 13, color::etiquetaFila);
        }
    };

    static constexpr float GAP = 8.f;

    void dibujarEntrando(const Lienzo& l, float x, float yc) const {
        if (!datos_.entra) {
            l.texto("Ninguno", x, yc, 12, color::etiqueta);
            return;
        }
        x += l.tarjeta(*datos_.entra, Estilo::Proceso, x, yc) + GAP;
        if (datos_.huecoDestino) {
            x += l.flecha(x, yc) + GAP;
            x += l.tarjeta(*datos_.huecoDestino, Estilo::Hueco, x, yc) + 10.f;
            l.texto(datos_.ajuste == Ajuste::Mejor ? "(hueco más chico)" : "(hueco más grande)",
                    x, yc, 12, color::etiqueta);
        }
    }

    void dibujarDescargando(const Lienzo& l, float x, float yc) const {
        if (!datos_.descargado) {
            l.texto("Ninguno", x, yc, 12, color::etiqueta);
            return;
        }
        x += l.tarjeta(*datos_.descargado, Estilo::Proceso, x, yc) + GAP;
        x += l.flecha(x, yc) + GAP;
        l.tarjeta(Tarjeta{0, datos_.descargado->tamanio, 0}, Estilo::Hueco, x, yc);
    }

    void dibujarCondensando(const Lienzo& l, float x, float yc) const {
        const auto& hs = datos_.huecosUnidos;
        if (hs.size() < 2) {
            l.texto("Ninguno", x, yc, 12, color::etiqueta);
            return;
        }

        Tarjeta resultado{0, 0, 0};
        if (datos_.huecoResultante) {
            resultado = *datos_.huecoResultante;
        } else {
            for (const Tarjeta& h : hs) resultado.tamanio += h.tamanio;
        }

        const float disponible = ANCHO - x - 14.f;
        float necesario = 20.f + GAP + l.anchoTarjeta(resultado);
        for (const Tarjeta& h : hs) necesario += l.anchoTarjeta(h) + GAP;
        necesario += static_cast<float>(hs.size() - 1) * (l.ancho("+", 15) + GAP);

        if (necesario <= disponible) {
            for (std::size_t i = 0; i < hs.size(); i++) {
                if (i > 0) x += l.mas(x, yc) + GAP;
                x += l.tarjeta(hs[i], Estilo::Hueco, x, yc) + GAP;
            }
        } else {
            x += l.tarjeta(hs.front(), Estilo::Hueco, x, yc) + GAP;
            const std::string resto = "+ " + std::to_string(hs.size() - 1) + " más";
            l.texto(resto, x, yc, 12, color::etiqueta);
            x += l.ancho(resto, 12) + GAP;
        }
        x += l.flecha(x, yc) + GAP;
        l.tarjeta(resultado, Estilo::HuecoNuevo, x, yc);
    }

    sf::Font fuente_;
    bool fuenteLista_ = false;
    sf::Vector2f pos_{0.f, 0.f};
    float escala_ = 1.f;

    DatosPanel datos_;
    int ciclosEspera_ = 0;
    int ultimoIdEspera_ = -1;
    int ultimoCiclo_ = -1;
};

} 

using ui::Tarjeta;

static std::vector<ui::DatosPanel> crearCiclosDeEjemplo() {
    std::vector<ui::DatosPanel> v;

    ui::DatosPanel c27;                                 
    c27.ciclo = 27;
    c27.enEspera = Tarjeta{9, 150, 6};
    c27.entra = Tarjeta{8, 200, 4};
    c27.huecoDestino = Tarjeta{0, 260, 0};
    v.push_back(c27);

    ui::DatosPanel c28;                                  
    c28.ciclo = 28;
    c28.enEspera = Tarjeta{10, 220, 3};
    c28.entra = Tarjeta{9, 150, 6};
    c28.huecoDestino = Tarjeta{0, 2560, 0};
    c28.descargado = Tarjeta{1, 300, 0};
    c28.huecosUnidos = {Tarjeta{0, 300, 0}, Tarjeta{0, 96, 0}};
    c28.huecoResultante = Tarjeta{0, 396, 0};
    v.push_back(c28);

    ui::DatosPanel c29;                                   
    c29.ciclo = 29;
    c29.enEspera = Tarjeta{11, 3000, 5};
    c29.entra = Tarjeta{10, 220, 3};
    c29.huecoDestino = Tarjeta{0, 396, 0};
    v.push_back(c29);

    ui::DatosPanel c30;                                   
    c30.ciclo = 30;
    c30.enEspera = Tarjeta{11, 3000, 5};  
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
