#include <iostream>
#include <string>
using namespace std;

const int MAX = 10;
const int NOTAS = 3;

class Estudiante
{
public:
    string codigo;
    string nombre;
    int edad;

    Estudiante()
    {
        codigo = "00";
        nombre = "--";
        edad = 0;
    }

    Estudiante(string cod, string nom, int ed)
    {
        codigo = cod;
        nombre = nom;
        edad = ed;
    }
};

class Registro
{
public:
    Estudiante lista[MAX];
    int contador = 0;
    int contadorCodigos = 0;

    void registrar()
    {
        if (contador >= MAX)
        {
            cout << "Cupo lleno!" << endl;
            return;
        }

        string cod = to_string(contadorCodigos);
        contadorCodigos++;
        string nom;
        int ed;

        cout << "\n--- Registrar ---" << endl;
        cout << "Codigo: " << cod << endl;
        cout << "Nombre: ";
        cin >> nom;
        do
        {
            cout << "Edad: ";
            cin >> ed;

            if (cin.fail())
            {
                cin.clear();
                cin.ignore(10000, '\n');
                ed = 0;
            }

            // Verificar rango (1 a 100)
            if (ed < 1 || ed > 100)
            {
                cout << "ERROR: Ingrese edad válida (1-100)." << endl;
            }
        } while (ed < 1 || ed > 100);

        lista[contador] = Estudiante(cod, nom, ed);
        contador++;
        cout << "Estudianteregistrado" << endl;
    }

    void mostrarTodos()
    {
        cout << "\n--- Lista ---" << endl;
        if (contador == 0)
        {
            cout << "Vacio." << endl;
            return;
        }
        for (int i = 0; i < contador; i++)
        {
            cout << lista[i].codigo << " - " << lista[i].nombre << " (" << lista[i].edad << " años)" << endl;
        }
    }

    int buscar(string cod)
    {
        for (int i = 0; i < contador; i++)
        {
            if (lista[i].codigo == cod)
            {
                return i;
            }
        }
        return -1;
    }
};

class Calificaciones
{
public:
    float matriz[MAX][NOTAS];

    Calificaciones()
    {
        for (int i = 0; i < MAX; i++)
        {
            for (int j = 0; j < NOTAS; j++)
            {
                matriz[i][j] = 0;
            }
        }
    }

    void asignar(int indice)
    {
        if (indice == -1)
        {
            cout << "Estudiante no encontrado." << endl;
            return;
        }

        cout << "Ingrese " << NOTAS << " notas:" << endl;
        for (int j = 0; j < NOTAS; j++)
        {
            cout << "Nota " << (j + 1) << ": ";
            cin >> matriz[indice][j];

            if (matriz[indice][j] < 0 || matriz[indice][j] > 5)
            {
                cout << "Nota debe ser 0-5." << endl;
            }
        }
        cout << "Notas asignadas!" << endl;
    }

    void mostrarPromedio(int indice, string nombre)
    {
        if (indice == -1)
        {
            cout << "No encontrado." << endl;
            return;
        }

        float suma = 0;
        for (int j = 0; j < NOTAS; j++)
        {
            suma += matriz[indice][j];
        }

        cout << "Promedio de " << nombre << ": " << (suma / NOTAS) << endl;
    }

    void mostrarMatriz(Registro &reg)
    {
        cout << "\n--- Matriz de Notas ---" << endl;
        if (reg.contador == 0)
        {
            cout << "Vacío." << endl;
            return;
        }

        for (int i = 0; i < reg.contador; i++)
        {
            cout << reg.lista[i].codigo << " - " << reg.lista[i].nombre << ": ";
            for (int j = 0; j < NOTAS; j++)
            {
                cout << matriz[i][j] << "  ";
            }
            cout << endl;
        }
    }
};

int main()
{

    cout << "==============================" << endl;
    cout << "  Sistema de Estudiantes      " << endl;
    cout << "==============================" << endl;

    Registro reg;
    Calificaciones cal;
    int opcion;

    while (true)
    {
        cout << "\n--- MENU ---" << endl;
        cout << "1. Registrar Estudiante" << endl;
        cout << "2. Mostrar Todos" << endl;
        cout << "3. Buscar por Codigo" << endl;
        cout << "4. Asignar Notas" << endl;
        cout << "5. Ver Promedio" << endl;
        cout << "6. Ver Matriz" << endl;
        cout << "7. Salir" << endl;
        cout << "Opcion: ";
        cin >> opcion;

        if (opcion == 1)
        {
            reg.registrar();
        }
        else if (opcion == 2)
        {
            reg.mostrarTodos();
        }
        else if (opcion == 3)
        {
            string cod;
            cout << "Codigo: ";
            cin >> cod;
            int indice = reg.buscar(cod);
            if (indice != -1)
            {
                cout << "Encontrado: " << reg.lista[indice].nombre << endl;
            }
            else
            {
                cout << "No encontrado." << endl;
            }
        }
        else if (opcion == 4)
        {
            string cod;
            cout << "Codigo: ";
            cin >> cod;
            int indice = reg.buscar(cod);
            cal.asignar(indice);
        }
        else if (opcion == 5)
        {
            string cod;
            cout << "Codigo: ";
            cin >> cod;
            int indice = reg.buscar(cod);
            if (indice != -1)
            {
                cal.mostrarPromedio(indice, reg.lista[indice].nombre);
            }
            else
            {
                cout << "No encontrado." << endl;
            }
        }
        else if (opcion == 6)
        {
            cal.mostrarMatriz(reg);
        }
        else if (opcion == 7)
        {
            cout << "Saliendo..." << endl;
            break;
        }
        else
        {
            cout << "Opcion no valida." << endl;
        }
    }

    return 0;
}
