// FUNCION PRINCIPAL DEL PROYECTO
//librerias
#include <iostream> //entradas y salidas
#include <stdio.h>
#include "funciones.hpp"

//Espacio de nombres
using namespace std;

//prototipos de funciones

//funcion principal
int main(){

    int seleccion;
    bool salir = false;

    do{
        system("pause");
        //Menu principal
        cout << "--| COLOCADOR DE PROCESOS |--" << endl;
        cout << "Seleccionar metodo de colocacion......1" << endl;
        cout << "Ajustar tamanio de memoria............2" << endl;
        cout << "Salir.................................3" << endl;
        cout << "-SELECCION: ";
        cin >> seleccion;

        switch (seleccion){
        case 1:
                tipo_metodo();
            break;
        case 2:
                //Ajuste de tamaño
            break;
        case 3:
            !salir; 
            break;
        default:
            cout << "Esta opcion no existe!!";
            system("pause");
            break;
        }

        if (entro)
        {
            out << "Entra Proceso " << nuevo.aTexto() << "\n";
            rr.agregar(nuevo);
            out << mem.aTexto() << "\n";
            est.admitidos++;
        }
        else
        {
            Turno t = rr.atender();
            out << "Atendiendo proceso " << t.antes.aTexto() << "\n";
            mem.actualizarcuanto(t.antes.id, t.consumido);  
            mostrarEstado(out, mem, rr, &t.despues);
            string lista = rr.listaTexto();
            out << "Lista RR " << (lista.empty() ? "(vacia)" : lista) << "\n";

            if (t.termino)
            {
                out << "Eliminando proceso " << t.despues.aTexto() << "\n";
                mem.liberar(t.despues.id);
                out << mem.aTexto() << "\n";

                int antes = mem.cantidadHuecos();
                mem.condensar();
                if (mem.cantidadHuecos() < antes)
                {
                    out << "Condensando huecos\n" << mem.aTexto() << "\n";
                }
                est.terminados++;
            }
            else
            {
                out << mem.aTexto() << "\n"; 
            }
        }
    }

    cout << "Puedes cerrar esta ventana!!";

    return 0;
} 



