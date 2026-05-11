#include <iostream>
#include <vector>
#include <fstream>
#include <climits>

using namespace std;

struct processo
{
    string id;
    int arrivo;
    int durata;
    int restante;
    int p;
};

int main()
{
    ifstream file("input.txt");

    if (!file.is_open())
    {
        cout << "Errore apertura file!" << endl;
        return 1;
    }

    int nproc;
    file >> nproc;

    vector<processo> Processi(nproc);

    for (int i = 0; i < nproc; i++)
    {
        file >> Processi[i].id
             >> Processi[i].arrivo
             >> Processi[i].durata
             >> Processi[i].p;

        Processi[i].restante = Processi[i].durata;
    }

    file.close();

    int tempo = 0;
    int completati = 0;

    while (completati < nproc)
    {
        int best = -1;

        // scegli processo migliore disponibile
        for (int i = 0; i < nproc; i++)
        {
            if (Processi[i].arrivo <= tempo && Processi[i].restante > 0)
            {
                if (best == -1 ||
                    Processi[i].p > Processi[best].p)
                {
                    best = i;
                }
            }
        }

        if (best == -1)
        {
            cout << "IDLE ";
            tempo++;
            continue;
        }

        cout << Processi[best].id << " ";

        Processi[best].restante--;

        if (Processi[best].restante == 0)
            completati++;

        tempo++;
    }

    cout << endl;

    return 0;
}