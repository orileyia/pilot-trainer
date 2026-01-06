#include <iostream>
#include <vector>
#include <memory>
#include <thread>
#include <chrono>
#include <conio.h> // For _kbhit() and _getch()
#include "aircraft.h"
#include "instruments.h"

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

int main() {
    Aircraft aircraft;
    std::vector<std::unique_ptr<Instrument>> instruments;

    instruments.push_back(std::make_unique<Altimeter>(aircraft));
    instruments.push_back(std::make_unique<RadarAltimeter>(aircraft));
    instruments.push_back(std::make_unique<AirspeedIndicator>(aircraft));
    instruments.push_back(std::make_unique<AoAIndicator>(aircraft));
    instruments.push_back(std::make_unique<EnergyInstrument>(aircraft));
    instruments.push_back(std::make_unique<ThrustInstrument>(aircraft));
    instruments.push_back(std::make_unique<WarningSystem>(aircraft));
    instruments.push_back(std::make_unique<ArtificialHorizon>(aircraft));

    while (true) {
        if (_kbhit()) {
            char input = _getch();
            if (input == 'w') {
                aircraft.changeAoA(0.5);
            } else if (input == 's') {
                aircraft.changeAoA(-0.5);
            } else if (input == 'r' || input == 'R') {
                aircraft.restartEngines();
            }
        }

        clearScreen();
        std::cout << "--- Aircraft Instruments ---" << std::endl;
        std::cout << "(W/S to change AoA | R to Restart Engines)" << std::endl;

        for (const auto& instrument : instruments) {
            instrument->display();
        }

        std::cout << "--------------------------" << std::endl;

        aircraft.update();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    return 0;
}

