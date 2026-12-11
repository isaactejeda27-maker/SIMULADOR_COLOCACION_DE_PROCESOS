#include "modulos.hpp"
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include <deque>
#include <optional>
#include <vector>

const unsigned ANCHO = 1100, ALTO = 800;
const float PILA_X = 330.f, PILA_Y = 120.f, PILA_W = 280.f, PILA_H = 420.f;
const float MARGEN = 8.f, FILA_W = PILA_W - 2 * MARGEN, CARRIL_X = 30.f, PANEL_X = 760.f;
const sf::Color FONDO_ARRIBA(27, 72, 122), FONDO_ABAJO(13, 53, 104), PANEL(180, 183, 185), TINTA(13, 53, 104);
const sf::Color AZUL(71, 128, 172), AZUL_OSC(56, 116, 159), AZUL_CLARO(190, 215, 235), BLANCO(235, 242, 248), GRIS(150, 175, 205);
const sf::Color FILA(255, 253, 247), ROJO(196, 86, 86), ROSA(232, 140, 155), ROJO_TEXTO(200, 40, 40);

sf::Color mezclar(sf::Color a, sf::Color b, float t)
{
    auto mez = [&](int x, int y) { return static_cast<uint8_t>(x + (y - x) * clamp(t, 0.f, 1.f)); };
    return sf::Color(mez(a.r, b.r), mez(a.g, b.g), mez(a.b, b.b));
}

void texto(sf::RenderWindow& w, const sf::Font& f, const string& s, unsigned tam, sf::Vector2f pos, sf::Color color = TINTA, bool centrado = false)
{
    sf::Text t(f, sf::String::fromUtf8(s.begin(), s.end()), tam);
    sf::FloatRect b = t.getLocalBounds();
    if (centrado) t.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f});
    t.setFillColor(color);
    t.setPosition(pos);
    w.draw(t);
}

void pintar(sf::RenderWindow& w, sf::Shape& forma, sf::Color relleno, sf::Color borde, float grosor)
{
    forma.setFillColor(relleno);
    forma.setOutlineThickness(grosor);
    forma.setOutlineColor(borde);
    w.draw(forma);
}

void caja(sf::RenderWindow& w, sf::Vector2f pos, sf::Vector2f tam, sf::Color relleno, sf::Color borde, float grosor)
{
    sf::RectangleShape r(tam);
    r.setPosition(pos);
    pintar(w, r, relleno, borde, grosor);
}

void circulo(sf::RenderWindow& w, sf::Vector2f pos, float radio, sf::Color relleno, float grosor = 0.f, float escalaY = 1.f)
{
    sf::CircleShape c(radio);
    c.setOrigin({radio, radio});
    c.setScale({1.f, escalaY});
    c.setPosition(pos);
    pintar(w, c, relleno, TINTA, grosor);
}

void poligono(sf::RenderWindow& w, const vector<sf::Vector2f>& pts, sf::Color relleno, sf::Color borde = TINTA, float grosor = 0.f)
{
    sf::ConvexShape p(pts.size());
    for (size_t i = 0; i < pts.size(); i++) p.setPoint(i, pts[i]);
    pintar(w, p, relleno, borde, grosor);
}

void trazo(sf::RenderWindow& w, const vector<sf::Vector2f>& pts, sf::Color c = TINTA)
{
    for (sf::Vector2f d : {sf::Vector2f{0.f, 0.f}, sf::Vector2f{1.f, 0.f}, sf::Vector2f{0.f, 1.f}})
    {
        sf::VertexArray va(sf::PrimitiveType::LineStrip);
        for (sf::Vector2f p : pts) va.append(sf::Vertex{p + d, c});
        w.draw(va);
    }
}

bool moverHacia(sf::Vector2f& p, sf::Vector2f destino, float paso)
{
    sf::Vector2f d = destino - p;
    float dist = hypot(d.x, d.y);
    p = dist <= paso ? destino : p + d / dist * paso;
    return dist <= paso;
}

struct FilaVisual
{
    PCB pcb;
    sf::Vector2f pos;
    deque<sf::Vector2f> camino;
    bool atendiendo = false;
    float brillo = 0.f, t = 0.f;
};

class VistaRR
{
    private:
        Memoria mem;
        PlanificadorRR rr;
        GeneradorProcesos gen;

        const int pausaMs = 5000;
        int fase = 0;

        vector<FilaVisual> filas, saliendo;
        float tCiclo = 0.f, tDicho = 0.f;
        bool dichoRojo = false;
        string dichoGato;

        float altoFila() const { return clamp((PILA_H - 2 * MARGEN) / max<int>(1, filas.size()), 18.f, 56.f); }
        sf::Vector2f lugar(size_t i) const { return {PILA_X + MARGEN, PILA_Y + MARGEN + i * altoFila() + 3.f}; }
        void decir(const string& s, bool rojo = false) { dichoGato = s; dichoRojo = rojo; tDicho = 1.8f; }

        void entrar()
        {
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
                filas.push_back({listo, {PILA_X + PILA_W + 60.f, PILA_Y + PILA_H - 20.f}, {}, false, 1.f});
                decir("Entra P" + to_string(listo.id) + " " + listo.aTexto());
            }
            else decir("Sin espacio para P" + to_string(listo.id) + ", espera", true);
        }

        void atender()
        {
            if (rr.vacia() || filas.empty()) return;
            Turno t = rr.atender();
            mem.actualizarcuanto(t.antes.id, t.consumido);
            FilaVisual f = filas.front();
            filas.erase(filas.begin());
            f.atendiendo = false;
            f.pcb = t.despues;
            if (t.termino)
            {
                mem.liberar(t.despues.id);
                mem.condensar();
                saliendo.push_back(f);
                decir("¡Adiós P" + to_string(t.despues.id) + "!");
            }
            else
            {
                f.camino.clear();
                f.camino.push_back({CARRIL_X, f.pos.y});
                filas.push_back(f);
                filas.back().camino.push_back({CARRIL_X, lugar(filas.size() - 1).y});
            }
        }

        void dibujarFila(sf::RenderWindow& w, const sf::Font& font, const PCB& p, sf::Vector2f pos, sf::Color relleno, uint8_t alfa)
        {
            float alto = altoFila();
            relleno.a = alfa;
            sf::Color borde = TINTA, letra = BLANCO;
            borde.a = letra.a = alfa;
            caja(w, pos, {FILA_W, alto - 6.f}, relleno, borde, 2.f);
            texto(w, font, p.aTexto(), clamp(alto * 0.42f, 12.f, 22.f), pos + sf::Vector2f{FILA_W / 2.f, (alto - 6.f) / 2.f}, letra, true);
        }

        void dibujarGato(sf::RenderWindow& w, const sf::Font& font, sf::Vector2f c)
        {
            vector<sf::Vector2f> cola;
            for (int i = 0; i <= 20; i++)
                cola.push_back({c.x + 38.f + 55.f * i / 20.f, c.y + 118.f - 30.f * i / 20.f + sin(i * 0.3f) * 9.f * i / 20.f});
            trazo(w, cola, GRIS);
            circulo(w, {c.x, c.y + 85.f}, 48.f, FILA, 3.f);
            for (float dx : {-22.f, 22.f}) circulo(w, {c.x + dx, c.y + 130.f}, 11.f, FILA, 2.5f, 0.7f);
            for (float lado : {-1.f, 1.f})
                poligono(w, {{c.x + lado * 50.f, c.y - 22.f}, {c.x + lado * 44.f, c.y - 66.f}, {c.x + lado * 10.f, c.y - 50.f}}, FILA, TINTA, 3.f);
            circulo(w, c, 55.f, FILA, 3.f);
            for (float lado : {-1.f, 1.f})
            {
                circulo(w, {c.x + lado * 20.f, c.y - 8.f}, 5.f, TINTA);
                circulo(w, {c.x + lado * 34.f, c.y + 16.f}, 7.f, sf::Color(ROSA.r, ROSA.g, ROSA.b, 110));
                for (int k = 0; k < 3; k++)
                    trazo(w, {{c.x + lado * 30.f, c.y + 8.f + k * 7.f}, {c.x + lado * 78.f, c.y + k * 17.f}}, GRIS);
            }
            circulo(w, {c.x, c.y + 7.f}, 3.5f, ROSA);
            trazo(w, {{c.x - 13.f, c.y + 15.f}, {c.x - 6.5f, c.y + 21.f}, {c.x, c.y + 15.f}, {c.x + 6.5f, c.y + 21.f}, {c.x + 13.f, c.y + 15.f}});
            if (tDicho > 0.f)
            {
                sf::Color color = dichoRojo ? ROJO_TEXTO : TINTA;
                sf::Vector2f pos = {c.x + 75.f, c.y - 95.f};
                float ancho = sf::Text(font, sf::String::fromUtf8(dichoGato.begin(), dichoGato.end()), 18).getLocalBounds().size.x + 24.f;
                poligono(w, {{pos.x + 10.f, pos.y + 36.f}, {pos.x + 26.f, pos.y + 36.f}, {pos.x - 8.f, pos.y + 55.f}}, FILA, color, 2.f);
                caja(w, pos, {ancho, 36.f}, FILA, color, 2.f);
                texto(w, font, dichoGato, 18, pos + sf::Vector2f{ancho / 2.f, 18.f}, color, true);
            }
        }

    public:
        VistaRR(Metodo m, int memKB, int q, int tamMax, int cuantoMax, unsigned semilla)
            : mem(memKB, m, 32), rr(q), gen(tamMax, cuantoMax, 32, semilla){}

        bool tecla(char32_t c)
        {
            return c == 'e' || c == 'E';
        }

        void actualizar(float dt)
        {
            tCiclo += dt * 1000.f;
            if (tDicho > 0.f) tDicho -= dt;
            if (fase == 0) { entrar(); fase = 1; }
            if (fase == 1 && tCiclo >= 0.35f * pausaMs) { if (!filas.empty()) filas.front().atendiendo = true; fase = 2; }
            if (fase == 2 && tCiclo >= 0.65f * pausaMs) { atender(); fase = 3; }
            if (fase == 3 && tCiclo >= pausaMs) { tCiclo = 0.f; fase = 0; }

            float paso = 650.f * clamp(3000.f / pausaMs, 1.f, 8.f) * dt;
            for (size_t i = 0; i < filas.size(); i++)
            {
                FilaVisual& f = filas[i];
                if (moverHacia(f.pos, f.camino.empty() ? lugar(i) : f.camino.front(), paso) && !f.camino.empty()) f.camino.pop_front();
                f.brillo = max(0.f, f.brillo - dt * 0.8f);
            }
            for (FilaVisual& s : saliendo) { s.t += dt; s.pos.x += 220.f * dt; }
            saliendo.erase(remove_if(saliendo.begin(), saliendo.end(), [](const FilaVisual& s) { return s.t > 1.2f; }), saliendo.end());
        }

        void dibujar(sf::RenderWindow& w, const sf::Font& font)
        {
            sf::VertexArray fondo(sf::PrimitiveType::TriangleStrip, 4);
            fondo[0] = sf::Vertex{{0.f, 0.f}, FONDO_ARRIBA};
            fondo[1] = sf::Vertex{{0.f, float(ALTO)}, FONDO_ABAJO};
            fondo[2] = sf::Vertex{{float(ANCHO), 0.f}, FONDO_ARRIBA};
            fondo[3] = sf::Vertex{{float(ANCHO), float(ALTO)}, FONDO_ABAJO};
            w.draw(fondo);
            texto(w, font, "Simulador Round Robin", 30, {40.f, 22.f}, BLANCO);
            caja(w, {PILA_X + (PILA_W - 120.f) / 2.f, PILA_Y - 50.f}, {120.f, 50.f}, PANEL, TINTA, 3.f);
            texto(w, font, "RR", 28, {PILA_X + PILA_W / 2.f, PILA_Y - 25.f}, TINTA, true);
            caja(w, {PILA_X, PILA_Y}, {PILA_W, PILA_H}, PANEL, TINTA, 3.f);

            float yA = PILA_Y + 25.f, yB = PILA_Y + PILA_H - 25.f;
            trazo(w, {{PILA_X - 5.f, yA}, {PILA_X - 22.f, yA + 22.f}, {PILA_X - 22.f, yB - 22.f}, {PILA_X - 5.f, yB}}, GRIS);
            poligono(w, {{PILA_X - 3.f, yB + 2.f}, {PILA_X - 17.f, yB - 2.f}, {PILA_X - 6.f, yB - 14.f}}, GRIS);

            for (const FilaVisual& f : filas)
                dibujarFila(w, font, f.pcb, f.pos, f.atendiendo ? AZUL_OSC : mezclar(AZUL, AZUL_CLARO, f.brillo), 255);
            for (const FilaVisual& s : saliendo)
                dibujarFila(w, font, s.pcb, s.pos, ROJO, static_cast<uint8_t>(255.f * max(0.f, 1.f - s.t / 1.2f)));

            if (filas.empty()) texto(w, font, "(vacía)", 20, {PILA_X + PILA_W / 2.f, PILA_Y + PILA_H / 2.f}, AZUL_OSC, true);
            else
            {
                bool atiende = filas.front().atendiendo;
                float mitad = altoFila() / 2.f - 12.f;
                texto(w, font, atiende ? "<- atendiendo" : "<- frente", 15, {PILA_X + PILA_W + 10.f, lugar(0).y + mitad}, atiende ? BLANCO : GRIS);
                if (filas.size() > 1) texto(w, font, "<- final", 15, {PILA_X + PILA_W + 10.f, lugar(filas.size() - 1).y + mitad}, GRIS);
            }

            texto(w, font, "E salir", 16, {PANEL_X, ALTO - 34.f}, GRIS);
            dibujarGato(w, font, {PILA_X + PILA_W / 2.f, 632.f});
        }
};

int leerInt(const string& pregunta, int porDefecto)
{
    cout << pregunta << " [" << porDefecto << "]: ";
    string linea;
    getline(cin >> ws, linea);
    if (linea.empty()) return porDefecto;
    try { return stoi(linea); } catch (...) { return porDefecto; }
}

const char* nombreMetodo(Metodo m)
{
    return m == Metodo::MEJOR_AJUSTE ? "Mejor ajuste" : "Peor ajuste";
}

int main()
{
    cout << " Simulador\n" << "1. Mejor ajuste\n" << "2. Peor ajuste\n";
    int modo = leerInt("Opcion", 1);

    Metodo m;

    switch(modo)
    {
        case 1:
            m = Metodo::MEJOR_AJUSTE;
            break;

        case 2:
            m = Metodo::PEOR_AJUSTE;
            break;

        default:
            cout << "Opcion incorrecta\n";
            return 0;
    }

    int memMB;
    do
    {
        memMB = leerInt("Memoria en MB (1, 4 u 8)", 4);

        if(memMB != 1 && memMB != 4 && memMB != 8)
        {
            cout << "Valor incorrecto. Solo se permite 1, 4 u 8 MB.\n";
        }

    } while(memMB != 1 && memMB != 4 && memMB != 8);
    int memKB = memMB * 1024;


    int quantum;
    do
    {
        quantum = leerInt("Cuanto del sistema el quantum", 2);

        if(quantum < 1)
        {
            cout << "El quantum debe ser mayor que 0.\n";
        }

    } while(quantum < 1);

    int tamMax=1024;
    do
    {
        tamMax = leerInt("Tamanio maximo del proceso", 1024);

        if(tamMax < 1 && tamMax>memKB)
        {
            cout << "El quantum debe ser mayor que 0 y menor al tamanio maximo de memoria.\n";
        }

    } while(tamMax < 1 && tamMax>memKB);


    int cuantoMax;
    do
    {
        cuantoMax = leerInt("Cuanto maximo de un proceso", 10);

        if(cuantoMax < 1)
        {
            cout << "Debe ser mayor que 0.\n";
        }

    } while(cuantoMax < 1);

    cout << "Usando: " << nombreMetodo(m) << "\n";

    cout << "Intentando cargar fuente...\n";

    sf::Font font;
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf"))
    {
        cout << "No se encontro una fuente. Copia arial.ttf junto al programa.\n";
        return 1;
    }

    cout << "Fuente cargada correctamente\n";

    VistaRR vista(m, memKB, quantum, tamMax, cuantoMax, random_device{}());

    sf::RenderWindow window(sf::VideoMode({ANCHO, ALTO}), "Simulador Round Robin");
    window.setFramerateLimit(60);
    sf::Clock reloj;

    while (window.isOpen())
    {
        while (const optional evento = window.pollEvent())
        {
            if (evento->is<sf::Event::Closed>()) window.close();
            else if (const auto* txt = evento->getIf<sf::Event::TextEntered>())
                if (vista.tecla(txt->unicode)) window.close();
        }

        vista.actualizar(min(reloj.restart().asSeconds(), 0.1f));
        vista.dibujar(window, font);
        window.display();
    }

    return 0;
}