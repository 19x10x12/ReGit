#include <iostream>
#include <string>
#include <cstdlib>

using namespace std;

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

int main() {
    int keuze = 0;
    string input;
    string command;

    while (true) {
        clearScreen();
        cout << "=========================================\n";
        cout << "        ReGit - Simpele Git Tool         \n";
        cout << "=========================================\n\n";
        cout << "Kies een actie:\n";
        cout << "  [1] Clone een repository (plak link)\n";
        cout << "  [2] Status bekijken (git status)\n";
        cout << "  [3] Wijzigingen ophalen (git pull)\n";
        cout << "  [4] Alles klaarzetten (git add .)\n";
        cout << "  [5] Commit maken (typ bericht)\n";
        cout << "  [6] Wijzigingen uploaden (git push)\n";
        cout << "  [0] Afsluiten\n\n";
        cout << "Jouw keuze: ";

        if (!(cin >> keuze)) {
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }
        cin.ignore(); // Negeer overgebleven enter

        if (keuze == 0) {
            break;
        }

        cout << "\n";

        switch (keuze) {
            case 1:
                cout << "Plak de GitHub URL: ";
                getline(cin, input);
                command = "git clone \"" + input + "\"";
                break;
            case 2:
                command = "git status";
                break;
            case 3:
                command = "git pull";
                break;
            case 4:
                command = "git add .";
                break;
            case 5:
                cout << "Typ je commit-bericht: ";
                getline(cin, input);
                command = "git commit -m \"" + input + "\"";
                break;
            case 6:
                command = "git push";
                break;
            default:
                cout << "Ongeldige keuze.\n";
                system("pause");
                continue;
        }

        cout << "\nUitvoeren: " << command << "\n";
        cout << "-----------------------------------------\n";
        system(command.c_str());
        cout << "-----------------------------------------\n\n";
        system("pause");
    }

    return 0;
}
