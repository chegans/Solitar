#include <iostream>
#include "board.h"

using std::cout;
using std::cin;
using std::endl;

int main() {
    try {
        // 1. Brett erstellen
        Board board;
        
        cout << "Geben Sie die Brettgroesse ein (Zeilen Spalten): ";
        cin >> board;
        
        cout << "\nStartbrett:" << endl;
        cout << board;

        // 2. Kontinuierlicher Zugmodus
        int moveCount = 0;
        bool continuePlaying = true;
        
        cout << "\n=== SPIEL BEGINNT ===" << endl;
        cout << "Geben Sie Zuege im Format (x y direction) ein." << endl;
        cout << "Zum Beenden geben Sie -1 -1 -1 ein." << endl;
        cout << "Richtungen: 0=Hoch, 1=Rechts, 2=Runter, 3=Links" << endl;
        
        while (continuePlaying) {
            int x, y, direction;
            
            cout << "\nZug " << moveCount << " (x y direction): ";
            cin >> x >> y >> direction;
            
            // Beenden-Check
            if (x == -1 && y == -1 && direction == -1) {
                cout << "Spiel wird beendet..." << endl;
                break;
            }
            
            // Move Objekt erstellen
            Move move(x, y, direction);
            
            // Zug ueberpruefen und ausfuehren
            if (board.isValidMove(move)) {
                board.executeMove(move);
                moveCount++;
                
                cout << "✅ Zug erfolgreich!" << endl;
                cout << "Aktuelles Brett:" << endl;
                cout << board;
                
                // Gewinn-Check
                if (board.getStoneCount() == 1) {
                    cout << "🎉 GLÜCKWUNSCH! Sie haben gewonnen! Nur 1 Stein uebrig." << endl;
                    continuePlaying = false;
                }
                
            } else {
                cout << "❌ Ungueltiger Zug! Bitte versuchen Sie es erneut." << endl;
            }
        }

        // 3. Endstatus anzeigen
        cout << "\n=== SPIEL ENDE ===" << endl;
        cout << "Sie haben insgesamt " << moveCount << " Zuege gemacht." << endl;
        cout << "Finales Brett:" << endl;
        cout << board;
        
        cout << "Danke fuer das Spielen!" << endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Fehler: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}
