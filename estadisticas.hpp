#pragma once

#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

inline void mostrarEstadisticas(const string& metodo, int memKB, int quantum, int ciclos, int admitidos, int terminados, int ciclosEspera, double sumaOcupacion, long long sumaAtencion){

    // Evita divisiones entre cero si el usuario sale antes del primer ciclo
    double ocupacionMedia = (ciclos > 0) ? sumaOcupacion / ciclos : 0.0;
    double porcEspera     = (ciclos > 0) ? 100.0 * ciclosEspera / ciclos : 0.0;
    double procPorCiclo   = (ciclos > 0) ? static_cast<double>(terminados) / ciclos : 0.0;
    int enMemoria         = admitidos - terminados;   // aun sin terminar
    double atencionMedia  = (terminados > 0) ? static_cast<double>(sumaAtencion) / terminados : 0.0;

    cout << "------ ESTADISTICAS DE LA SIMULACION:\n ";

    cout << "\n-- Configuracion --\n";
    cout << "Metodo de colocacion          : " << metodo << "\n";
    cout << "Memoria total                 : " << memKB << " KB\n";
    cout << "Cuanto del sistema            : " << quantum << "\n";

    cout << "\n-- Resultados --\n";
    cout << "Ciclos ejecutados             : " << ciclos << "\n";
    cout << "Procesos admitidos            : " << admitidos << "\n";
    cout << "Procesos atendidos (total)    : " << terminados << "\n";
    cout << "Procesos aun en memoria       : " << enMemoria << "\n";

    cout << std::fixed << std::setprecision(2);
    cout << "Ocupacion media memoria  (%)  : " << ocupacionMedia << " %\n";
    cout << "Ciclos sin espacio            : " << ciclosEspera << " (" << porcEspera << " %)\n";
    cout << "Procesos terminados/ciclo     : " << procPorCiclo << "\n";

    if (terminados > 0)
        cout << "Tiempo medio de atencion  : " << atencionMedia << " ciclos\n";
    else
        cout << "Tiempo medio de atencion  : sin datos (ningun proceso termino)\n";

}