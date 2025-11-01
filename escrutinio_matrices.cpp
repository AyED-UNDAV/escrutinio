#include "funciones_escrutinio.cpp"

using namespace std;

int buscarNumeroLista(Partido partidos[MAX_PARTIDOS], int numeroListaBuscado)
{
    int posEncontrada = -1;
    int pos = 0;

    while (pos < MAX_PARTIDOS && posEncontrada == -1)
    {
        if (partidos[pos].numeroLista == numeroListaBuscado)
        {
            posEncontrada = pos;
        }
        pos++;
    }

    return posEncontrada;
}

void mostrarGanador(int votosPorMesa[][MAX_MESAS], Partido partidos[MAX_PARTIDOS])
{
    int maxVotos = -1;
    int posMax = -1;
    for (int posFil = 0; posFil < MAX_PARTIDOS; posFil++)
    {
        int votosPorFila = 0;
        for (int posCol = 0; posCol < MAX_MESAS; posCol++)
        {
            votosPorFila += votosPorMesa[posFil][posCol];
        }

        if (votosPorFila > maxVotos)
        {
            maxVotos = votosPorFila;
            posMax = posFil;
        }
    }

    cout << "El ganador es " << partidos[posMax].nombrePartido << " con " << maxVotos << " votos" << endl;
}

void imprimirVoto(Voto voto)
{
    cout << "***** VOTO *****" << endl;
    cout << "Lista: " << voto.numeroLista << endl;
    cout << "Mesa: " << voto.mesa << endl;
}

void mostrarGanadorPorMesa(int votosPorMesa[][MAX_MESAS], Partido partidos[])
{

    for (int posCol = 0; posCol < MAX_MESAS; posCol++)
    {
        int maxCol = -1;
        int posMax = -1;
        for (int posFil = 0; posFil < MAX_PARTIDOS; posFil++)
        {
            if (votosPorMesa[posFil][posCol] > maxCol)
            {
                maxCol = votosPorMesa[posFil][posCol];
                posMax = posFil;
            }
        }

        if (maxCol > 0)
        {
            cout << "El ganador de la mesa " << posCol << " es el " << partidos[posMax].nombrePartido << endl;
        }
        else
        {
            cout << "En la mesa " << posCol << " no hubo votos" << endl;
        }
    }
}

int main()
{
    Partido partidos[MAX_PARTIDOS];

    int votosPorMesa[MAX_PARTIDOS][MAX_MESAS] = {0};

    inicializarPartidos(partidos);

    Voto voto = dameVotoAProcesar();

    while (voto.circuito != -1 && voto.mesa != -1)
    {
        imprimirVoto(voto);
        int posLista = buscarNumeroLista(partidos, voto.numeroLista);
        if (posLista != -1)
        {
            int fila = posLista;
            int columna = voto.mesa;

            votosPorMesa[fila][columna] = votosPorMesa[fila][columna] + 1;
        }
        voto = dameVotoAProcesar();
    }
    // mostrar ganador de la elección (punto 1)
    mostrarGanador(votosPorMesa, partidos);

    // mostrar ganador por mesa (punto 3)
    mostrarGanadorPorMesa(votosPorMesa, partidos);

    return EXIT_SUCCESS;
}