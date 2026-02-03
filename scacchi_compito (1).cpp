#include <iostream>
#include <string>
#include <cctype>

using namespace std;

enum Pezzo
{
    VUOTO = 0,
    PEDONE = 1,
    TORRE = 2,
    CAVALLO = 3,
    ALFIERE = 4,
    REGINA = 5,
    RE = 6,

    BIANCO = 8,
    NERO = 16
};

struct Posizione
{
    int riga;
    int colonna;
};

int scacchiera[8][8];
bool turnoBianco = true;
Posizione reBianco = {7, 4};
Posizione reNero = {0, 4};

void inizializzaScacchiera()
{
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            scacchiera[i][j] = VUOTO;
        }
    }

    for (int j = 0; j < 8; j++)
    {
        scacchiera[1][j] = PEDONE | NERO;
        scacchiera[6][j] = PEDONE | BIANCO;
    }

    scacchiera[0][0] = scacchiera[0][7] = TORRE | NERO;
    scacchiera[0][1] = scacchiera[0][6] = CAVALLO | NERO;
    scacchiera[0][2] = scacchiera[0][5] = ALFIERE | NERO;
    scacchiera[0][3] = REGINA | NERO;
    scacchiera[0][4] = RE | NERO;

    scacchiera[7][0] = scacchiera[7][7] = TORRE | BIANCO;
    scacchiera[7][1] = scacchiera[7][6] = CAVALLO | BIANCO;
    scacchiera[7][2] = scacchiera[7][5] = ALFIERE | BIANCO;
    scacchiera[7][3] = REGINA | BIANCO;
    scacchiera[7][4] = RE | BIANCO;
}

string ottieniEmoji(int pezzo)
{
    if (pezzo == VUOTO)
        return "·";

    int tipo = pezzo & 7;
    bool bianco = (pezzo & BIANCO) != 0;

    switch (tipo)
    {
    case PEDONE:
        return bianco ? "♙" : "♟";
    case TORRE:
        return bianco ? "♖" : "♜";
    case CAVALLO:
        return bianco ? "♘" : "♞";
    case ALFIERE:
        return bianco ? "♗" : "♝";
    case REGINA:
        return bianco ? "♕" : "♛";
    case RE:
        return bianco ? "♔" : "♚";
    default:
        return "·";
    }
}

void stampaScacchiera()
{
    cout << "\n  a b c d e f g h" << endl;
    cout << "  ----------------" << endl;

    for (int i = 0; i < 8; i++)
    {
        cout << 8 - i << "|";
        for (int j = 0; j < 8; j++)
        {
            string emoji = ottieniEmoji(scacchiera[i][j]);
            cout << emoji << " ";
        }
        cout << "|" << 8 - i << endl;
    }

    cout << "  ----------------" << endl;
    cout << "  a b c d e f g h" << endl;

    cout << "\nTurno: " << (turnoBianco ? "♔ Bianco" : "♚ Nero") << endl;
}

bool posizioneValida(const Posizione &pos)
{
    return pos.riga >= 0 && pos.riga < 8 && pos.colonna >= 0 && pos.colonna < 8;
}

bool pezziUguali(const Posizione &a, const Posizione &b)
{
    return a.riga == b.riga && a.colonna == b.colonna;
}

bool pezzoDelGiocatoreCorretto(int pezzo)
{
    if (pezzo == VUOTO)
        return false;

    if (turnoBianco)
    {
        return (pezzo & BIANCO) != 0;
    }
    else
    {
        return (pezzo & NERO) != 0;
    }
}

Posizione parsePosizione(const string &pos)
{
    Posizione risultato = {-1, -1};

    if (pos.length() != 2)
        return risultato;

    char colonnaChar = tolower(pos[0]);
    char rigaChar = pos[1];

    if (colonnaChar < 'a' || colonnaChar > 'h')
        return risultato;
    if (rigaChar < '1' || rigaChar > '8')
        return risultato;

    risultato.colonna = colonnaChar - 'a';
    risultato.riga = 8 - (rigaChar - '0');

    return risultato;
}

bool mossaPedone(const Posizione &da, const Posizione &a)
{
    int pezzo = scacchiera[da.riga][da.colonna];
    bool bianco = (pezzo & BIANCO) != 0;
    int direzione = bianco ? -1 : 1;

    int pezzoArrivo = scacchiera[a.riga][a.colonna];

    if (a.colonna == da.colonna)
    {
        if (pezzoArrivo != VUOTO)
            return false;

        if (a.riga == da.riga + direzione)
        {
            return true;
        }

        if (bianco && da.riga == 6 && a.riga == 4)
        {
            if (scacchiera[5][da.colonna] == VUOTO && scacchiera[4][da.colonna] == VUOTO)
            {
                return true;
            }
        }

        if (!bianco && da.riga == 1 && a.riga == 3)
        {
            if (scacchiera[2][da.colonna] == VUOTO && scacchiera[3][da.colonna] == VUOTO)
            {
                return true;
            }
        }
    }

    if (abs(a.colonna - da.colonna) == 1 && a.riga == da.riga + direzione)
    {
        if (pezzoArrivo != VUOTO)
        {
            bool arrivoBianco = (pezzoArrivo & BIANCO) != 0;
            if (bianco != arrivoBianco)
            {
                return true;
            }
        }
    }

    return false;
}

bool mossaTorre(const Posizione &da, const Posizione &a)
{
    if (da.riga != a.riga && da.colonna != a.colonna)
        return false;

    int pezzoArrivo = scacchiera[a.riga][a.colonna];
    if (pezzoArrivo != VUOTO)
    {
        int pezzoPartenza = scacchiera[da.riga][da.colonna];
        bool partenzaBianco = (pezzoPartenza & BIANCO) != 0;
        bool arrivoBianco = (pezzoArrivo & BIANCO) != 0;
        if (partenzaBianco == arrivoBianco)
            return false;
    }

    if (da.riga == a.riga)
    {
        int passo = (a.colonna > da.colonna) ? 1 : -1;
        for (int c = da.colonna + passo; c != a.colonna; c += passo)
        {
            if (scacchiera[da.riga][c] != VUOTO)
                return false;
        }
    }
    else
    {
        int passo = (a.riga > da.riga) ? 1 : -1;
        for (int r = da.riga + passo; r != a.riga; r += passo)
        {
            if (scacchiera[r][da.colonna] != VUOTO)
                return false;
        }
    }

    return true;
}

bool mossaAlfiere(const Posizione &da, const Posizione &a)
{
    if (abs(da.riga - a.riga) != abs(da.colonna - a.colonna))
        return false;

    int pezzoArrivo = scacchiera[a.riga][a.colonna];
    if (pezzoArrivo != VUOTO)
    {
        int pezzoPartenza = scacchiera[da.riga][da.colonna];
        bool partenzaBianco = (pezzoPartenza & BIANCO) != 0;
        bool arrivoBianco = (pezzoArrivo & BIANCO) != 0;
        if (partenzaBianco == arrivoBianco)
            return false;
    }

    int passoRiga = (a.riga > da.riga) ? 1 : -1;
    int passoColonna = (a.colonna > da.colonna) ? 1 : -1;

    int r = da.riga + passoRiga;
    int c = da.colonna + passoColonna;

    while (r != a.riga && c != a.colonna)
    {
        if (scacchiera[r][c] != VUOTO)
            return false;
        r += passoRiga;
        c += passoColonna;
    }

    return true;
}

bool mossaRegina(const Posizione &da, const Posizione &a)
{
    return mossaTorre(da, a) || mossaAlfiere(da, a);
}

bool mossaRe(const Posizione &da, const Posizione &a)
{
    int diffRiga = abs(da.riga - a.riga);
    int diffColonna = abs(da.colonna - a.colonna);

    if (diffRiga > 1 || diffColonna > 1)
        return false;

    int pezzoArrivo = scacchiera[a.riga][a.colonna];
    if (pezzoArrivo != VUOTO)
    {
        int pezzoPartenza = scacchiera[da.riga][da.colonna];
        bool partenzaBianco = (pezzoPartenza & BIANCO) != 0;
        bool arrivoBianco = (pezzoArrivo & BIANCO) != 0;
        if (partenzaBianco == arrivoBianco)
            return false;
    }

    return true;
}

bool mossaCavallo(const Posizione &da, const Posizione &a)
{
    int diffRiga = abs(da.riga - a.riga);
    int diffColonna = abs(da.colonna - a.colonna);

    if (!((diffRiga == 2 && diffColonna == 1) || (diffRiga == 1 && diffColonna == 2)))
    {
        return false;
    }

    int pezzoArrivo = scacchiera[a.riga][a.colonna];
    if (pezzoArrivo != VUOTO)
    {
        int pezzoPartenza = scacchiera[da.riga][da.colonna];
        bool partenzaBianco = (pezzoPartenza & BIANCO) != 0;
        bool arrivoBianco = (pezzoArrivo & BIANCO) != 0;
        if (partenzaBianco == arrivoBianco)
            return false;
    }

    return true;
}

bool mossaValidaPerScacco(const Posizione &da, const Posizione &a)
{
    if (!posizioneValida(da) || !posizioneValida(a))
        return false;
    if (pezziUguali(da, a))
        return false;

    int pezzoPartenza = scacchiera[da.riga][da.colonna];
    int pezzoArrivo = scacchiera[a.riga][a.colonna];

    if (pezzoPartenza == VUOTO)
        return false;

    bool partenzaBianco = (pezzoPartenza & BIANCO) != 0;
    bool arrivoBianco = (pezzoArrivo & BIANCO) != 0;
    if (pezzoArrivo != VUOTO && partenzaBianco == arrivoBianco)
        return false;

    int tipo = pezzoPartenza & 7;

    switch (tipo)
    {
    case PEDONE:
        return mossaPedone(da, a);
    case TORRE:
        return mossaTorre(da, a);
    case CAVALLO:
        return mossaCavallo(da, a);
    case ALFIERE:
        return mossaAlfiere(da, a);
    case REGINA:
        return mossaRegina(da, a);
    case RE:
        return mossaRe(da, a);
    default:
        return false;
    }
}

bool mossaValida(const Posizione &da, const Posizione &a)
{
    if (!posizioneValida(da) || !posizioneValida(a))
        return false;
    if (pezziUguali(da, a))
        return false;

    int pezzoPartenza = scacchiera[da.riga][da.colonna];

    if (pezzoPartenza == VUOTO)
        return false;
    if (!pezzoDelGiocatoreCorretto(pezzoPartenza))
        return false;

    int tipo = pezzoPartenza & 7;

    switch (tipo)
    {
    case PEDONE:
        return mossaPedone(da, a);
    case TORRE:
        return mossaTorre(da, a);
    case CAVALLO:
        return mossaCavallo(da, a);
    case ALFIERE:
        return mossaAlfiere(da, a);
    case REGINA:
        return mossaRegina(da, a);
    case RE:
        return mossaRe(da, a);
    default:
        return false;
    }
}

Posizione trovaRe(bool bianco)
{
    int coloreCercato = bianco ? BIANCO : NERO;

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            int tipo = scacchiera[i][j] & 7;
            if (tipo == RE && (scacchiera[i][j] & coloreCercato))
            {
                return {i, j};
            }
        }
    }

    Posizione nonTrovato = {-1, -1};
    return nonTrovato;
}

bool reSottoScacco(bool bianco)
{
    Posizione rePos = trovaRe(bianco);
    if (!posizioneValida(rePos))
        return true;

    int coloreNemico = bianco ? NERO : BIANCO;

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            int pezzo = scacchiera[i][j];
            if (pezzo != VUOTO && (pezzo & coloreNemico))
            {
                Posizione posNemico = {i, j};
                if (mossaValidaPerScacco(posNemico, rePos))
                {
                    return true;
                }
            }
        }
    }

    return false;
}

void promuoviPedone(const Posizione &pos)
{
    int pezzo = scacchiera[pos.riga][pos.colonna];
    bool bianco = (pezzo & BIANCO) != 0;

    cout << "\n♙ PROMOZIONE PEDONE!" << endl;
    cout << "Scegli il pezzo in cui promuovere:" << endl;
    cout << "1. ♕ Regina" << endl;
    cout << "2. ♖ Torre" << endl;
    cout << "3. ♗ Alfiere" << endl;
    cout << "4. ♘ Cavallo" << endl;

    int scelta;
    bool sceltaValida = false;

    while (!sceltaValida)
    {
        cout << "Scelta (1-4): ";
        string input;
        getline(cin, input);

        if (input.length() == 1 && isdigit(input[0]))
        {
            scelta = input[0] - '0';

            if (scelta >= 1 && scelta <= 4)
            {
                sceltaValida = true;

                int nuovoPezzo;
                switch (scelta)
                {
                case 1:
                    nuovoPezzo = REGINA;
                    break;
                case 2:
                    nuovoPezzo = TORRE;
                    break;
                case 3:
                    nuovoPezzo = ALFIERE;
                    break;
                case 4:
                    nuovoPezzo = CAVALLO;
                    break;
                }

                scacchiera[pos.riga][pos.colonna] = nuovoPezzo | (bianco ? BIANCO : NERO);
            }
            else
            {
                cout << "Scelta non valida!" << endl;
            }
        }
        else
        {
            cout << "Inserisci un numero!" << endl;
        }
    }
}

bool esisteMossaLegale(bool bianco)
{
    bool turnoBackup = turnoBianco;
    turnoBianco = bianco;

    for (int r1 = 0; r1 < 8; r1++)
    {
        for (int c1 = 0; c1 < 8; c1++)
        {
            int pezzo = scacchiera[r1][c1];
            if (pezzo == VUOTO)
                continue;
            if (bianco && !(pezzo & BIANCO))
                continue;
            if (!bianco && !(pezzo & NERO))
                continue;

            Posizione da = {r1, c1};

            for (int r2 = 0; r2 < 8; r2++)
            {
                for (int c2 = 0; c2 < 8; c2++)
                {
                    Posizione a = {r2, c2};

                    if (!mossaValida(da, a))
                        continue;

                    int backup = scacchiera[r2][c2];
                    scacchiera[r2][c2] = pezzo;
                    scacchiera[r1][c1] = VUOTO;

                    bool sottoScacco = reSottoScacco(bianco);

                    scacchiera[r1][c1] = pezzo;
                    scacchiera[r2][c2] = backup;

                    if (!sottoScacco)
                    {
                        turnoBianco = turnoBackup;
                        return true;
                    }
                }
            }
        }
    }

    turnoBianco = turnoBackup;
    return false;
}

bool eseguiMossa(const Posizione &da, const Posizione &a)
{
    if (!mossaValida(da, a))
        return false;

    int pezzoPartenza = scacchiera[da.riga][da.colonna];
    bool pedoneChePuòPromuovere = ((pezzoPartenza & PEDONE) != 0);

    int scacchieraCopia[8][8];
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            scacchieraCopia[i][j] = scacchiera[i][j];
        }
    }

    scacchiera[a.riga][a.colonna] = pezzoPartenza;
    scacchiera[da.riga][da.colonna] = VUOTO;

    if ((pezzoPartenza & 7) == RE)

    {
        if ((pezzoPartenza & BIANCO) != 0)
        {
            reBianco = a;
        }
        else
        {
            reNero = a;
        }
    }

    if (reSottoScacco(turnoBianco))
    {
        for (int i = 0; i < 8; i++)
        {
            for (int j = 0; j < 8; j++)
            {
                scacchiera[i][j] = scacchieraCopia[i][j];
            }
        }

        if ((pezzoPartenza & RE) != 0)
        {
            if ((pezzoPartenza & BIANCO) != 0)
            {
                reBianco = da;
            }
            else
            {
                reNero = da;
            }
        }

        return false;
    }

    if (pedoneChePuòPromuovere)
    {
        bool bianco = (pezzoPartenza & BIANCO) != 0;
        if ((bianco && a.riga == 0) || (!bianco && a.riga == 7))
        {
            promuoviPedone(a);
        }
    }

    turnoBianco = !turnoBianco;

    bool avversarioScacco = reSottoScacco(turnoBianco);

    if (avversarioScacco)
    {
        if (!esisteMossaLegale(turnoBianco))
        {
            stampaScacchiera();
            cout << "\n♚♚ SCACCO MATTO! ♚♚" << endl;
            cout << (turnoBianco ? "Il Nero vince!" : "Il Bianco vince!") << endl;
            exit(0);
        }
        else
        {
            cout << "\n♚ SCACCO! ♚" << endl;
        }
    }

    return true;
}

void gioca()
{
    cout << "♔ SCACCHI ♚" << endl;
    cout << "Muovi con notazione algebrica (es: e2 e4)" << endl;
    cout << "Digita 'esci' per terminare" << endl;

    inizializzaScacchiera();

    while (true)
    {
        stampaScacchiera();

        cout << "\nInserisci mossa: ";
        string input;
        getline(cin, input);

        if (input == "esci")
        {
            cout << "Partita terminata." << endl;
            break;
        }

        size_t spazio = input.find(' ');
        if (spazio == string::npos)
        {
            cout << "Formato non valido. Usa: casaPartenza casaArrivo" << endl;
            continue;
        }

        string partenzaStr = input.substr(0, spazio);
        string arrivoStr = input.substr(spazio + 1);

        Posizione partenza = parsePosizione(partenzaStr);
        Posizione arrivo = parsePosizione(arrivoStr);

        if (!posizioneValida(partenza))
        {
            cout << "Casa di partenza non valida!" << endl;
            continue;
        }

        if (!posizioneValida(arrivo))
        {
            cout << "Casa di arrivo non valida!" << endl;
            continue;
        }

        if (eseguiMossa(partenza, arrivo))
        {
            cout << "Mossa eseguita: " << partenzaStr << " -> " << arrivoStr << endl;
        }
        else
        {
            cout << "Mossa non valida!" << endl;
        }
    }
}

int main()
{
    gioca();
    return 0;
}